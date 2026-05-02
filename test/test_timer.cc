//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#include "test/util/testutil.h"
#include "sparrow/timer.h"

TEST(TimerTest, StopWatchMeasuresTime) {
    sparrow::StopWatch sw;
    // Busy wait a tiny bit
    volatile int x = 0;
    for (int i = 0; i < 100000; ++i) x += i;
    (void)x;
    ASSERT_GT(sw.ElapsedNs(), 0);
}

TEST(TimerTest, StopWatchReset) {
    sparrow::StopWatch sw;
    volatile int x = 0;
    for (int i = 0; i < 100000; ++i) x += i;
    (void)x;
    int64_t t1 = sw.ElapsedMs();
    sw.Reset();
    int64_t t2 = sw.ElapsedMs();
    ASSERT_LE(t2, t1);
}

TEST(TimerTest, StopWatchElapsedMs) {
    sparrow::StopWatch sw;
    ASSERT_GE(sw.ElapsedMs(), 0);
}

TEST(TimerTest, DeadlineExpired) {
    sparrow::Deadline dl(0);
    ASSERT_TRUE(dl.IsExpired());
    ASSERT_EQ(dl.RemainingMs(), 0);
}

TEST(TimerTest, DeadlineNotExpired) {
    sparrow::Deadline dl(60000);  // 60 seconds
    ASSERT_TRUE(!dl.IsExpired());
    ASSERT_GT(dl.RemainingMs(), 0);
}

TEST(TimerTest, ScopedTimer) {
    // Just verify it doesn't crash
    {
        sparrow::ScopedTimer t("test_scope");
    }
    ASSERT_TRUE(true);
}

RUN_ALL_TESTS()
