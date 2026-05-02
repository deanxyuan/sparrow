//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#include "test/util/testutil.h"

#include <string>
#include <vector>

#include "sparrow/str.h"

TEST(StrTest, StrCat) {
    ASSERT_EQ(sp::StrCat("Hello", 1, 2, 3, 'a', 13.14), "Hello123a13.14");
    ASSERT_EQ(sp::StrCat(), "");
    ASSERT_EQ(sp::StrCat("only"), "only");
    ASSERT_EQ(sp::StrCat(42), "42");
}

TEST(StrTest, StrJoin) {
    std::vector<std::string> v = {"a", "b", "c"};
    ASSERT_EQ(sp::StrJoin(v, ","), "a,b,c");
    ASSERT_EQ(sp::StrJoin(v, ""), "abc");

    std::vector<std::string> single = {"only"};
    ASSERT_EQ(sp::StrJoin(single, ","), "only");

    std::vector<std::string> empty;
    ASSERT_EQ(sp::StrJoin(empty, ","), "");
}

TEST(StrTest, StrReplace) {
    ASSERT_EQ(sp::StrReplace("hello world", "world", "there"), "hello there");
    ASSERT_EQ(sp::StrReplace("foo bar foo", "foo", "baz"), "baz bar baz");
    ASSERT_EQ(sp::StrReplace("hello", "x", "y"), "hello");
    ASSERT_EQ(sp::StrReplace("hello", "", "y"), "hello");
    ASSERT_EQ(sp::StrReplace("", "x", "y"), "");
}

TEST(StrTest, Contains) {
    ASSERT_TRUE(sp::Contains("hello world", "world"));
    ASSERT_TRUE(sp::Contains("hello world", "hello"));
    ASSERT_TRUE(sp::Contains("hello", ""));
    ASSERT_TRUE(!sp::Contains("hello", "xyz"));
    ASSERT_TRUE(sp::Contains("hello", 'h'));
    ASSERT_TRUE(sp::Contains("hello", 'o'));
    ASSERT_TRUE(!sp::Contains("hello", 'x'));
}

TEST(StrTest, SplitInto) {
    std::string left, right;
    ASSERT_TRUE(sp::SplitInto("key=value", '=', &left, &right));
    ASSERT_EQ(left, "key");
    ASSERT_EQ(right, "value");

    ASSERT_TRUE(sp::SplitInto("a:b:c", ':', &left, &right));
    ASSERT_EQ(left, "a");
    ASSERT_EQ(right, "b:c");

    ASSERT_TRUE(!sp::SplitInto("no_delimiter", '=', &left, &right));
}

TEST(StrTest, ToNumber) {
    int iv;
    ASSERT_TRUE(sp::ToNumber("42", &iv));
    ASSERT_EQ(iv, 42);

    ASSERT_TRUE(sp::ToNumber("-100", &iv));
    ASSERT_EQ(iv, -100);

    double dv;
    ASSERT_TRUE(sp::ToNumber("3.14", &dv));
    ASSERT_GT(dv, 3.13);
    ASSERT_LT(dv, 3.15);

    ASSERT_TRUE(!sp::ToNumber<int>("", &iv));
    ASSERT_TRUE(!sp::ToNumber<int>("abc", &iv));
}

TEST(StrTest, ToString) {
    ASSERT_EQ(sp::ToString(42), "42");
    ASSERT_EQ(sp::ToString(std::string("hello")), "hello");
}

RUN_ALL_TESTS()
