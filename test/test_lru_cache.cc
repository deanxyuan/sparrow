//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#include "test/util/testutil.h"
#include "sparrow/lru_cache.h"

TEST(LRUCacheTest, PutGet) {
    sparrow::LRUCache<std::string, int> cache(3);
    cache.Put("a", 1);
    cache.Put("b", 2);
    ASSERT_TRUE(cache.Contains("a"));
    ASSERT_EQ(*cache.Get("a"), 1);
    ASSERT_EQ(*cache.Get("b"), 2);
    ASSERT_TRUE(cache.Get("c") == nullptr);
}

TEST(LRUCacheTest, Eviction) {
    sparrow::LRUCache<int, int> cache(2);
    cache.Put(1, 100);
    cache.Put(2, 200);
    cache.Put(3, 300);  // evicts 1
    ASSERT_TRUE(!cache.Contains(1));
    ASSERT_TRUE(cache.Contains(2));
    ASSERT_TRUE(cache.Contains(3));
    ASSERT_EQ(cache.Size(), 2u);
}

TEST(LRUCacheTest, GetUpdatesLRU) {
    sparrow::LRUCache<int, int> cache(2);
    cache.Put(1, 100);
    cache.Put(2, 200);
    cache.Get(1);        // access 1, makes 2 LRU
    cache.Put(3, 300);   // evicts 2
    ASSERT_TRUE(cache.Contains(1));
    ASSERT_TRUE(!cache.Contains(2));
    ASSERT_TRUE(cache.Contains(3));
}

TEST(LRUCacheTest, Erase) {
    sparrow::LRUCache<int, int> cache(3);
    cache.Put(1, 100);
    cache.Put(2, 200);
    cache.Erase(1);
    ASSERT_TRUE(!cache.Contains(1));
    ASSERT_EQ(cache.Size(), 1u);
}

TEST(LRUCacheTest, Clear) {
    sparrow::LRUCache<int, int> cache(3);
    cache.Put(1, 100);
    cache.Put(2, 200);
    cache.Clear();
    ASSERT_EQ(cache.Size(), 0u);
    ASSERT_TRUE(!cache.Contains(1));
}

RUN_ALL_TESTS()
