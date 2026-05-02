//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#include "test/util/testutil.h"

#ifdef SPARROW_HAS_COMPRESSION
#include "sparrow/compression.h"

TEST(CompressionTest, GzipRoundtrip) {
    std::string original = "Hello, World! This is a test of gzip compression.";
    std::string compressed = sparrow::GzipCompress(original);
    ASSERT_TRUE(!compressed.empty());
    std::string decompressed = sparrow::GzipDecompress(compressed);
    ASSERT_EQ(original, decompressed);
}

TEST(CompressionTest, ZlibRoundtrip) {
    std::string original = "Hello, World! This is a test of zlib compression.";
    std::string compressed = sparrow::ZlibCompress(original);
    ASSERT_TRUE(!compressed.empty());
    std::string decompressed = sparrow::ZlibDecompress(compressed);
    ASSERT_EQ(original, decompressed);
}

TEST(CompressionTest, CompressReducesSize) {
    std::string original(1000, 'A');  // 1000 As
    std::string compressed = sparrow::GzipCompress(original);
    ASSERT_LT(compressed.size(), original.size());
}

TEST(CompressionTest, EmptyInput) {
    ASSERT_EQ(sparrow::GzipCompress(std::string()), "");
    ASSERT_EQ(sparrow::GzipDecompress(std::string()), "");
}
#else
TEST(CompressionTest, Skipped) {
    // Compression module not built (zlib not found)
    ASSERT_TRUE(true);
}
#endif

RUN_ALL_TESTS()
