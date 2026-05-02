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
#include <thread>
#include <vector>

#include "sparrow/sync.h"

TEST(SyncTest, LatchBasic) {
    sparrow::Latch latch(1);
    latch.CountDown();
    latch.Wait();  // should not block
    ASSERT_TRUE(true);
}

TEST(SyncTest, LatchMultiCount) {
    sparrow::Latch latch(3);
    std::atomic<int> value(0);
    std::thread t([&]() {
        latch.Wait();
        value.store(42);
    });
    latch.CountDown();
    latch.CountDown();
    latch.CountDown();
    t.join();
    ASSERT_EQ(value.load(), 42);
}

TEST(SyncTest, LatchCountDownBy) {
    sparrow::Latch latch(5);
    latch.CountDown(5);
    latch.Wait();
    ASSERT_TRUE(true);
}

TEST(SyncTest, SemaphoreBasic) {
    sparrow::Semaphore sem(1);
    sem.Acquire();
    std::atomic<bool> done(false);
    std::thread t([&]() {
        sem.Acquire();
        done.store(true);
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    ASSERT_TRUE(!done.load());
    sem.Release();
    t.join();
    ASSERT_TRUE(done.load());
}

TEST(SyncTest, SemaphoreMultiRelease) {
    sparrow::Semaphore sem(0);
    std::atomic<int> count(0);
    std::vector<std::thread> threads;
    for (int i = 0; i < 3; ++i) {
        threads.emplace_back([&]() {
            sem.Acquire();
            ++count;
        });
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    ASSERT_EQ(count.load(), 0);
    sem.Release(3);
    for (auto& t : threads) t.join();
    ASSERT_EQ(count.load(), 3);
}

TEST(SyncTest, OnceFlagRunsOnce) {
    sparrow::OnceFlag once;
    int count = 0;
    auto fn = [&]() { ++count; };
    std::vector<std::thread> threads;
    for (int i = 0; i < 10; ++i) {
        threads.emplace_back([&]() { once.Do(fn); });
    }
    for (auto& t : threads) t.join();
    ASSERT_EQ(count, 1);
}

RUN_ALL_TESTS()
