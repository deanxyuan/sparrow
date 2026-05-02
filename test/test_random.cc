//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#include "test/util/testutil.h"

#include <algorithm>
#include <string>
#include <thread>
#include <vector>

#include "sparrow/random.h"

TEST(RandomTest, RandomIntRange) {
    for (int i = 0; i < 100; ++i) {
        int v = sp::RandomInt(10, 20);
        ASSERT_GE(v, 10);
        ASSERT_LE(v, 20);
    }
}

TEST(RandomTest, RandomDoubleRange) {
    for (int i = 0; i < 100; ++i) {
        double v = sp::RandomDouble(0.0, 1.0);
        ASSERT_GE(v, 0.0);
        ASSERT_LE(v, 1.0);
    }
}

TEST(RandomTest, RandomStringLength) {
    ASSERT_EQ(sp::RandomString(10).size(), 10u);
    ASSERT_EQ(sp::RandomString(0).size(), 0u);
}

TEST(RandomTest, RandomStringAlphanumeric) {
    std::string s = sp::RandomString(100);
    for (char c : s) {
        ASSERT_TRUE((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'));
    }
}

TEST(RandomTest, RandomBytesSize) {
    ASSERT_EQ(sp::RandomBytes(16).size(), 16u);
    ASSERT_EQ(sp::RandomBytes(0).size(), 0u);
}

TEST(RandomTest, RandomBytesNotAllSame) {
    std::string a = sp::RandomBytes(64);
    std::string b = sp::RandomBytes(64);
    ASSERT_NE(a, b);
}

TEST(RandomTest, Shuffle) {
    std::vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    std::vector<int> original = v;
    sp::Shuffle(v);
    ASSERT_EQ(v.size(), original.size());
    std::sort(v.begin(), v.end());
    ASSERT_EQ(v[0], original[0]);
    ASSERT_EQ(v[9], original[9]);
}

TEST(RandomTest, ThreadSafety) {
    std::vector<std::string> results(4);
    std::vector<std::thread> threads;
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back([&results, i]() { results[i] = sp::RandomString(32); });
    }
    for (auto& t : threads) t.join();
    for (size_t i = 0; i < results.size(); ++i) {
        ASSERT_EQ(results[i].size(), 32u);
    }
}

RUN_ALL_TESTS()
