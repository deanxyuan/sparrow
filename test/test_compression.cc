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
