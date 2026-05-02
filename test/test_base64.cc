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

#include <string>

#include "sparrow/base64.h"

TEST(Base64Test, EncodeDecodeRoundtrip) {
    std::string original = "Hello, World!";
    std::string encoded = sparrow::Base64Encode(original);
    ASSERT_TRUE(!encoded.empty());
    std::string decoded = sparrow::Base64Decode(encoded);
    ASSERT_EQ(original, decoded);
}

TEST(Base64Test, EncodeEmpty) {
    std::string encoded = sparrow::Base64Encode(std::string(""));
    ASSERT_EQ(encoded, "");
}

TEST(Base64Test, DecodeInvalid) {
    std::string result = sparrow::Base64Decode("!!!invalid!!!");
    ASSERT_TRUE(result.empty());
}

TEST(Base64Test, KnownVector) {
    std::string encoded = sparrow::Base64Encode(std::string("Man"));
    ASSERT_EQ(encoded, "TWFu");
}

TEST(Base64UrlTest, EncodeDecodeRoundtrip) {
    std::string original = "Hello, World!";
    std::string encoded = sparrow::Base64UrlEncode(original, INCLUDE_PADDING);
    ASSERT_TRUE(!encoded.empty());
    std::string decoded = sparrow::Base64UrlDecode(encoded, REQUIRE_PADDING);
    ASSERT_EQ(original, decoded);
}

TEST(Base64UrlTest, NoPadding) {
    std::string original = "Hello, World!";
    std::string encoded = sparrow::Base64UrlEncode(original, OMIT_PADDING);
    ASSERT_EQ(encoded.find('='), std::string::npos);
    std::string decoded = sparrow::Base64UrlDecode(encoded, IGNORE_PADDING);
    ASSERT_EQ(original, decoded);
}

TEST(Base64UrlTest, DecodeInvalid) {
    std::string result = sparrow::Base64UrlDecode("!!!", REQUIRE_PADDING);
    ASSERT_TRUE(result.empty());
}

RUN_ALL_TESTS()
