//
// Copyright 2023 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#include "test/util/testutil.h"

#include "sparrow/hash.h"

#include <string>

static std::string Hex(const unsigned char *input, int32_t len) {
    std::string result;
    result.reserve(2 * len);
    for (int32_t i = 0; i < len; i++) {
        char temp[8] = {0};
        int bytes = snprintf(temp, sizeof(temp), "%02X", input[i]);
        result.append(temp, bytes);
    }
    return result;
}

TEST(hash, murmur32) {
    uint32_t h = sp::hash32("hello", 0u);
    ASSERT_NE(h, 0u);
    uint32_t h2 = sp::hash32("hello", 0u);
    ASSERT_EQ(h, h2);  // deterministic
}

TEST(hash, murmur64) {
    uint64_t h = sp::hash64(std::string("hello"), 0u);
    ASSERT_NE(h, 0u);
}

TEST(hash, crc16) {
    uint16_t c = sp::Crc16("hello", 5);
    ASSERT_NE(c, 0);
}

TEST(hash, crc32) {
    uint32_t c = sp::Crc32("hello", 5);
    ASSERT_NE(c, 0u);
}

TEST(hash, md5_streaming) {
    const char *data = "HelloWorld";
    sp::MD5 md5;
    md5.Update(data, 5);   // "Hello"
    md5.Update(data + 5, 5); // "World"

    unsigned char result[sp::MD5::DigestSize()];
    md5.Finish(result);

    // MD5("HelloWorld") = 68E109F0F40CA72A15E05CC22786F8E6
    ASSERT_EQ(Hex(result, static_cast<int32_t>(sp::MD5::DigestSize())),
              "68E109F0F40CA72A15E05CC22786F8E6");
}

TEST(hash, md5_oneshot) {
    unsigned char result[sp::MD5::DigestSize()];
    sp::MD5::Compute("HelloWorld", 10, result);

    ASSERT_EQ(Hex(result, static_cast<int32_t>(sp::MD5::DigestSize())),
              "68E109F0F40CA72A15E05CC22786F8E6");
}

TEST(hash, sha1_streaming) {
    const char *data = "HelloWorld";
    sp::SHA1 sha1;
    sha1.Update(data, 5);
    sha1.Update(data + 5, 5);

    unsigned char result[sp::SHA1::DigestSize()];
    sha1.Finish(result);

    // SHA1("HelloWorld") = DB8AC1C259EB89D4A131B253BACFCA5F319D54F2
    ASSERT_EQ(Hex(result, static_cast<int32_t>(sp::SHA1::DigestSize())),
              "DB8AC1C259EB89D4A131B253BACFCA5F319D54F2");
}

TEST(hash, sha1_oneshot) {
    unsigned char result[sp::SHA1::DigestSize()];
    sp::SHA1::Compute("HelloWorld", 10, result);

    ASSERT_EQ(Hex(result, static_cast<int32_t>(sp::SHA1::DigestSize())),
              "DB8AC1C259EB89D4A131B253BACFCA5F319D54F2");
}

TEST(hash, sha256_streaming) {
    const char *data = "HelloWorld";
    sp::SHA256 sha256;
    sha256.Update(data, 5);
    sha256.Update(data + 5, 5);

    unsigned char result[sp::SHA256::DigestSize()];
    sha256.Finish(result);

    // SHA256("HelloWorld") =
    // 872E4E50CE9990D8B041330C47C9DDD11BEC6B503AE9386A99DA8584E9BB12C4
    ASSERT_EQ(Hex(result, static_cast<int32_t>(sp::SHA256::DigestSize())),
              "872E4E50CE9990D8B041330C47C9DDD11BEC6B503AE9386A99DA8584E9BB12C4");
}

TEST(hash, sha256_oneshot) {
    unsigned char result[sp::SHA256::DigestSize()];
    sp::SHA256::Compute("HelloWorld", 10, result);

    ASSERT_EQ(Hex(result, static_cast<int32_t>(sp::SHA256::DigestSize())),
              "872E4E50CE9990D8B041330C47C9DDD11BEC6B503AE9386A99DA8584E9BB12C4");
}

RUN_ALL_TESTS()
