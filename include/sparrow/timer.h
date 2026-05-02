//
// Copyright 2025 The Sparrow Authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//      https://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef SPARROW_TIMER_H_
#define SPARROW_TIMER_H_

#include <chrono>
#include <cstdio>
#include <string>

namespace sparrow {

class StopWatch {
public:
    StopWatch()
        : start_(std::chrono::steady_clock::now()) {}

    void Reset() { start_ = std::chrono::steady_clock::now(); }

    int64_t ElapsedMs() const {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
                   std::chrono::steady_clock::now() - start_)
            .count();
    }

    int64_t ElapsedUs() const {
        return std::chrono::duration_cast<std::chrono::microseconds>(
                   std::chrono::steady_clock::now() - start_)
            .count();
    }

    int64_t ElapsedNs() const {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(
                   std::chrono::steady_clock::now() - start_)
            .count();
    }

private:
    std::chrono::steady_clock::time_point start_;
};

class Deadline {
public:
    Deadline(int64_t timeout_ms)
        : deadline_(std::chrono::steady_clock::now() + std::chrono::milliseconds(timeout_ms)) {}

    bool IsExpired() const { return std::chrono::steady_clock::now() >= deadline_; }

    int64_t RemainingMs() const {
        auto remain = std::chrono::duration_cast<std::chrono::milliseconds>(
            deadline_ - std::chrono::steady_clock::now());
        return remain.count() > 0 ? remain.count() : 0;
    }

private:
    std::chrono::steady_clock::time_point deadline_;
};

// ScopedTimer: prints elapsed time to stderr when destroyed.
// Usage: SPARROW_SCOPED_TIMER("operation name");
class ScopedTimer {
public:
    ScopedTimer(const std::string& name)
        : name_(name) {}
    ~ScopedTimer() {
        fprintf(stderr, "[TIMER] %s: %ld ms\n", name_.c_str(), sw_.ElapsedMs());
    }

private:
    std::string name_;
    StopWatch sw_;
};

}  // namespace sparrow

#endif  // SPARROW_TIMER_H_
