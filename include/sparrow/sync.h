//
// Copyright 2025 The Sparrow Authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// ...

#ifndef SPARROW_SYNC_H_
#define SPARROW_SYNC_H_

#include <condition_variable>
#include <mutex>

namespace sparrow {

class Latch {
public:
    explicit Latch(int count) : count_(count) {}

    void CountDown(int n = 1) {
        std::lock_guard<std::mutex> lock(mutex_);
        count_ -= n;
        if (count_ <= 0) cv_.notify_all();
    }

    void Wait() {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [this]() { return count_ <= 0; });
    }

private:
    int count_;
    std::mutex mutex_;
    std::condition_variable cv_;
};

class Semaphore {
public:
    explicit Semaphore(int count) : count_(count) {}

    void Acquire() {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [this]() { return count_ > 0; });
        --count_;
    }

    void Release(int n = 1) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            count_ += n;
        }
        cv_.notify_all();
    }

private:
    int count_;
    std::mutex mutex_;
    std::condition_variable cv_;
};

class OnceFlag {
public:
    OnceFlag() : done_(false) {}

    template <typename F>
    void Do(F&& f) {
        if (!done_) {
            std::lock_guard<std::mutex> lock(mutex_);
            if (!done_) {
                f();
                done_ = true;
            }
        }
    }

private:
    bool done_;
    std::mutex mutex_;
};

}  // namespace sparrow

#endif  // SPARROW_SYNC_H_
