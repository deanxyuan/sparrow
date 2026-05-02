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
#include "sparrow/uuid.h"

TEST(UUIDTest, GenerateIsValid) {
    sparrow::UUID u = sparrow::UUID::Generate();
    std::string s = u.ToString();
    ASSERT_TRUE(sparrow::UUID::IsValid(s));
}

TEST(UUIDTest, ToStringFormat) {
    sparrow::UUID u = sparrow::UUID::Generate();
    std::string s = u.ToString();
    ASSERT_EQ(s.size(), 36u);
    ASSERT_EQ(s[8], '-');
    ASSERT_EQ(s[13], '-');
    ASSERT_EQ(s[18], '-');
    ASSERT_EQ(s[23], '-');
}

TEST(UUIDTest, Version4) {
    sparrow::UUID u = sparrow::UUID::Generate();
    std::string s = u.ToString();
    // Version nibble is at position 14 (the char after the second hyphen)
    ASSERT_EQ(s[14], '4');
}

TEST(UUIDTest, Variant1) {
    sparrow::UUID u = sparrow::UUID::Generate();
    // Variant bits: data[8] high 2 bits = 10
    ASSERT_EQ((u.Data()[8] >> 6) & 0x03, 2u);
}

TEST(UUIDTest, Uniqueness) {
    sparrow::UUID u1 = sparrow::UUID::Generate();
    sparrow::UUID u2 = sparrow::UUID::Generate();
    ASSERT_NE(u1.ToString(), u2.ToString());
    ASSERT_TRUE(u1 != u2);
}

TEST(UUIDTest, DefaultIsZero) {
    sparrow::UUID u;
    ASSERT_EQ(u.ToString(), "00000000-0000-0000-0000-000000000000");
}

TEST(UUIDTest, FromStringRoundtrip) {
    sparrow::UUID u1 = sparrow::UUID::Generate();
    std::string s = u1.ToString();
    sparrow::UUID u2 = sparrow::UUID::FromString(s);
    ASSERT_EQ(u1.ToString(), u2.ToString());
    ASSERT_TRUE(u1 == u2);
}

TEST(UUIDTest, IsValid) {
    ASSERT_TRUE(sparrow::UUID::IsValid("550e8400-e29b-41d4-a716-446655440000"));
    ASSERT_TRUE(sparrow::UUID::IsValid("550E8400-E29B-41D4-A716-446655440000"));
    ASSERT_TRUE(!sparrow::UUID::IsValid("not-a-uuid"));
    ASSERT_TRUE(!sparrow::UUID::IsValid(""));
    ASSERT_TRUE(!sparrow::UUID::IsValid("550e8400-e29b-41d4-a716-44665544000"));  // too short
}

TEST(UUIDTest, FromStringInvalid) {
    sparrow::UUID u = sparrow::UUID::FromString("bad");
    ASSERT_EQ(u.ToString(), "00000000-0000-0000-0000-000000000000");
}

RUN_ALL_TESTS()
