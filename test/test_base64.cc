//
// Copyright 2025 The Sparrow Authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// ...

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
