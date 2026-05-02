//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#include "test/util/testutil.h"

#include <thread>
#include "sparrow/ring_buffer.h"

TEST(RingBufferTest, PushPop) {
    sparrow::RingBuffer<int, 4> rb;
    ASSERT_TRUE(rb.Empty());

    int val;
    ASSERT_TRUE(!rb.TryPop(&val));

    ASSERT_TRUE(rb.Push(1));
    ASSERT_TRUE(!rb.Empty());
    ASSERT_EQ(rb.Size(), 1u);

    ASSERT_TRUE(rb.TryPop(&val));
    ASSERT_EQ(val, 1);
    ASSERT_TRUE(rb.Empty());
}

TEST(RingBufferTest, FullAndWrap) {
    sparrow::RingBuffer<int, 4> rb;
    // Capacity 4 means 3 usable slots (1 wasted for full/empty detection)
    ASSERT_TRUE(rb.Push(1));
    ASSERT_TRUE(rb.Push(2));
    ASSERT_TRUE(rb.Push(3));
    ASSERT_TRUE(rb.Full());
    ASSERT_TRUE(!rb.Push(4));

    int val;
    ASSERT_TRUE(rb.TryPop(&val));
    ASSERT_EQ(val, 1);
    ASSERT_TRUE(!rb.Full());

    ASSERT_TRUE(rb.Push(4));

    ASSERT_TRUE(rb.TryPop(&val));
    ASSERT_EQ(val, 2);
    ASSERT_TRUE(rb.TryPop(&val));
    ASSERT_EQ(val, 3);
    ASSERT_TRUE(rb.TryPop(&val));
    ASSERT_EQ(val, 4);
    ASSERT_TRUE(rb.Empty());
}

TEST(RingBufferTest, Capacity) {
    sparrow::RingBuffer<int, 8> rb;
    ASSERT_EQ(rb.capacity(), 8u);
}

TEST(RingBufferTest, SPSCConcurrent) {
    sparrow::RingBuffer<int, 64> rb;
    std::atomic<bool> done(false);
    std::atomic<int> sum(0);

    std::thread producer([&]() {
        for (int i = 0; i < 1000; ++i) {
            while (!rb.Push(i)) {
                // spin wait
            }
        }
        done.store(true);
    });

    std::thread consumer([&]() {
        int val;
        int local_sum = 0;
        while (!done.load() || !rb.Empty()) {
            if (rb.TryPop(&val)) {
                local_sum += val;
            }
        }
        sum.store(local_sum);
    });

    producer.join();
    consumer.join();

    // Sum of 0..999 = 499500
    ASSERT_EQ(sum.load(), 499500);
}

RUN_ALL_TESTS()
