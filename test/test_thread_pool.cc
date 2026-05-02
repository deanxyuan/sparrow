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

#include "test/util/testutil.h"

#include <atomic>
#include <chrono>
#include <thread>
#include <vector>

#include "sparrow/thread_pool.h"

TEST(ThreadPoolTest, SubmitReturnsValue) {
    sparrow::ThreadPool pool(2);
    auto fut = pool.Submit([]() { return 42; });
    ASSERT_EQ(fut.get(), 42);
}

TEST(ThreadPoolTest, SubmitWithArgs) {
    sparrow::ThreadPool pool(2);
    auto fut = pool.Submit([](int a, int b) { return a + b; }, 10, 20);
    ASSERT_EQ(fut.get(), 30);
}

TEST(ThreadPoolTest, ParallelExecution) {
    sparrow::ThreadPool pool(4);
    std::vector<std::future<int>> futures;
    for (int i = 0; i < 100; ++i) {
        futures.push_back(pool.Submit([i]() { return i * i; }));
    }
    for (int i = 0; i < 100; ++i) {
        ASSERT_EQ(futures[i].get(), i * i);
    }
}

TEST(ThreadPoolTest, ConcurrentWrites) {
    sparrow::ThreadPool pool(4);
    std::atomic<int> counter(0);
    std::vector<std::future<void>> futures;
    for (int i = 0; i < 1000; ++i) {
        futures.push_back(pool.Submit([&counter]() { ++counter; }));
    }
    for (auto& f : futures) f.get();
    ASSERT_EQ(counter.load(), 1000);
}

TEST(ThreadPoolTest, Size) {
    sparrow::ThreadPool pool(3);
    ASSERT_EQ(pool.Size(), 3u);
}

RUN_ALL_TESTS()
