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
//

#include "test/util/testutil.h"

#include <string>
#include <vector>

#include "sparrow/format.h"
#include "sparrow/date.h"

using namespace sparrow;

TEST(FormatTest, StringSplitByChars) {
    std::vector<std::string> result;
    StringSplit("- This, a sample string.", " ,.-", &result);
    ASSERT_EQ(result.size(), 4u);
    ASSERT_EQ(result[0], "This");
    ASSERT_EQ(result[1], "a");
    ASSERT_EQ(result[2], "sample");
    ASSERT_EQ(result[3], "string");
}

TEST(FormatTest, StringSplitByPredicate) {
    auto r = StringSplit("- This, a sample string.", [](char c) -> bool {
        return c == ' ' || c == ',' || c == '.' || c == '-';
    });
    ASSERT_GE(r.size(), 4u);
    ASSERT_EQ(r[0], "This");
    ASSERT_EQ(r[1], "a");
    ASSERT_EQ(r[2], "sample");
    ASSERT_EQ(r[3], "string");
}

TEST(FormatTest, StartsWith) {
    ASSERT_TRUE(StartsWith("HelloWorld", "Hello"));
    ASSERT_TRUE(!StartsWith("HelloWorld", "World"));
    ASSERT_TRUE(StartsWith("abc", ""));
    ASSERT_TRUE(!StartsWith("", "abc"));
}

TEST(FormatTest, EndsWith) {
    ASSERT_TRUE(EndsWith("HelloWorld", "World"));
    ASSERT_TRUE(!EndsWith("HelloWorld", "Hello"));
    ASSERT_TRUE(EndsWith("abc", ""));
    ASSERT_TRUE(!EndsWith("", "abc"));
}

TEST(FormatTest, StripPrefix) {
    ASSERT_EQ(StripPrefix("HelloWorld", "Hello"), "World");
    ASSERT_EQ(StripPrefix("HelloWorld", "xxx"), "HelloWorld");
}

TEST(FormatTest, StripSuffix) {
    ASSERT_EQ(StripSuffix("HelloWorld", "World"), "Hello");
    ASSERT_EQ(StripSuffix("HelloWorld", "xxx"), "HelloWorld");
}

TEST(FormatTest, ConsumePrefix) {
    std::string s = "abc";
    ASSERT_TRUE(ConsumePrefix(&s, "a"));
    ASSERT_EQ(s, "bc");
    ASSERT_TRUE(!ConsumePrefix(&s, "x"));
}

TEST(FormatTest, ConsumeSuffix) {
    std::string s = "abcdef";
    ASSERT_TRUE(ConsumeSuffix(&s, "def"));
    ASSERT_EQ(s, "abc");
    ASSERT_TRUE(!ConsumeSuffix(&s, "xxx"));
}

TEST(FormatTest, Trim) {
    std::string s("   AbdcDEF ");
    ASSERT_EQ(StringTrim(s), "AbdcDEF");
    StringTrim(&s);
    ASSERT_EQ(s, "AbdcDEF");
}

TEST(FormatTest, ToUpper) {
    ASSERT_EQ(ToUpper("AbcDEF"), "ABCDEF");
    ASSERT_EQ(ToUpper(""), "");
}

TEST(FormatTest, ToLower) {
    ASSERT_EQ(ToLower("AbcDEF"), "abcdef");
    ASSERT_EQ(ToLower(""), "");
}

TEST(FormatTest, FormatBasic) {
    std::string f = Format("{} world{} {}", "Hello", '!', 123);
    ASSERT_EQ(f, "Hello world! 123");
}

TEST(FormatTest, FormatBraces) {
    ASSERT_EQ(Format("abc:{   {  !"), std::string("abc:{   {  !"));
    ASSERT_EQ(Format("abc:{   {}  !", "Hello"), std::string("abc:{   Hello  !"));
}

TEST(FormatTest, Asprintf) {
    std::string ip = "127.0.0.1";
    int port = 9527;
    ASSERT_EQ(Asprintf("address=>%s:%d", ip, port), "address=>127.0.0.1:9527");
}

TEST(FormatTest, Printf) {
    std::string name = "Austin";
    int age = 10;
    ASSERT_EQ(printf("My name is %s, i am %d years old", name, age),
              "My name is Austin, i am 10 years old");
}

TEST(FormatTest, StringCat) {
    std::string str = StringCat("Hello", 1, 2, 3, 'a', 13.14);
    ASSERT_EQ(str, "Hello123a13.14");
}

TEST(FormatTest, HexEncode) {
    std::string input;
    input.resize(3);
    input[0] = 0x23;
    input[1] = 0x4E;
    input[2] = 0xAC;

    std::string output = hex(input);
    ASSERT_EQ(output, "234EAC");
}

TEST(FormatTest, HexDecode) {
    std::string input;
    input.resize(3);
    input[0] = 0x23;
    input[1] = 0x4E;
    input[2] = 0xAC;

    std::string encoded = hex(input);
    std::string decoded = unhex(encoded);
    ASSERT_EQ(input, decoded);
}

TEST(FormatTest, HexLowercase) {
    std::string input;
    input.resize(1);
    input[0] = char(0xAB);
    ASSERT_EQ(hex<false>(input), "ab");
}

TEST(DateTest, DateTimeString) {
    std::string s = DateTimeString();
    ASSERT_EQ(s.size(), 19u);
    ASSERT_EQ(s[4], '-');
    ASSERT_EQ(s[7], '-');
    ASSERT_EQ(s[10], ' ');
    ASSERT_EQ(s[13], ':');
    ASSERT_EQ(s[16], ':');
}

TEST(DateTest, DateString) {
    std::string s = DateString();
    ASSERT_EQ(s.size(), 10u);
    ASSERT_EQ(s[4], '-');
    ASSERT_EQ(s[7], '-');
}

TEST(DateTest, Timestamps) {
    int64_t ms = GetCurrentMilliseconds();
    ASSERT_GT(ms, 0);

    int64_t ns1 = GetMonotonicNanoseconds();
    int64_t ns2 = GetMonotonicNanoseconds();
    ASSERT_GT(ns2, ns1);
}

RUN_ALL_TESTS()
