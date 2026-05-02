//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#include "test/util/testutil.h"
#include "sparrow/date.h"

TEST(Date, NowMs) {
    int64_t t1 = sp::NowMs();
    ASSERT_GT(t1, 0);
    sp::Sleep(10);
    int64_t t2 = sp::NowMs();
    ASSERT_GE(t2 - t1, 10);
}

TEST(Date, NowUs) {
    int64_t t1 = sp::NowUs();
    ASSERT_GT(t1, 0);
}

TEST(Date, DateTimeString) {
    std::string s = sp::DateTimeString();
    ASSERT_TRUE(!s.empty());
    // Format: YYYY-MM-DD HH:MM:SS
    ASSERT_EQ(s.size(), 19u);
}

TEST(Date, DateString) {
    std::string s = sp::DateString();
    ASSERT_TRUE(!s.empty());
    ASSERT_EQ(s.size(), 10u);  // YYYY-MM-DD
}

TEST(Date, ShortDateString) {
    std::string s = sp::ShortDateString();
    ASSERT_TRUE(!s.empty());
}

TEST(Date, TimeString24Hour) {
    std::string s = sp::TimeString24Hour();
    ASSERT_TRUE(!s.empty());
}

RUN_ALL_TESTS()
