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
#include <vector>

#include "sparrow/str.h"

TEST(StrTest, StrCat) {
    ASSERT_EQ(sparrow::StrCat("Hello", 1, 2, 3, 'a', 13.14), "Hello123a13.14");
    ASSERT_EQ(sparrow::StrCat(), "");
    ASSERT_EQ(sparrow::StrCat("only"), "only");
    ASSERT_EQ(sparrow::StrCat(42), "42");
}

TEST(StrTest, StrJoin) {
    std::vector<std::string> v = {"a", "b", "c"};
    ASSERT_EQ(sparrow::StrJoin(v, ","), "a,b,c");
    ASSERT_EQ(sparrow::StrJoin(v, ""), "abc");

    std::vector<std::string> single = {"only"};
    ASSERT_EQ(sparrow::StrJoin(single, ","), "only");

    std::vector<std::string> empty;
    ASSERT_EQ(sparrow::StrJoin(empty, ","), "");
}

TEST(StrTest, StrReplace) {
    ASSERT_EQ(sparrow::StrReplace("hello world", "world", "there"), "hello there");
    ASSERT_EQ(sparrow::StrReplace("foo bar foo", "foo", "baz"), "baz bar baz");
    ASSERT_EQ(sparrow::StrReplace("hello", "x", "y"), "hello");
    ASSERT_EQ(sparrow::StrReplace("hello", "", "y"), "hello");
    ASSERT_EQ(sparrow::StrReplace("", "x", "y"), "");
}

TEST(StrTest, Contains) {
    ASSERT_TRUE(sparrow::Contains("hello world", "world"));
    ASSERT_TRUE(sparrow::Contains("hello world", "hello"));
    ASSERT_TRUE(sparrow::Contains("hello", ""));
    ASSERT_TRUE(!sparrow::Contains("hello", "xyz"));
    ASSERT_TRUE(sparrow::Contains("hello", 'h'));
    ASSERT_TRUE(sparrow::Contains("hello", 'o'));
    ASSERT_TRUE(!sparrow::Contains("hello", 'x'));
}

TEST(StrTest, SplitInto) {
    std::string left, right;
    ASSERT_TRUE(sparrow::SplitInto("key=value", '=', &left, &right));
    ASSERT_EQ(left, "key");
    ASSERT_EQ(right, "value");

    ASSERT_TRUE(sparrow::SplitInto("a:b:c", ':', &left, &right));
    ASSERT_EQ(left, "a");
    ASSERT_EQ(right, "b:c");

    ASSERT_TRUE(!sparrow::SplitInto("no_delimiter", '=', &left, &right));
}

TEST(StrTest, ToNumber) {
    int iv;
    ASSERT_TRUE(sparrow::ToNumber("42", &iv));
    ASSERT_EQ(iv, 42);

    ASSERT_TRUE(sparrow::ToNumber("-100", &iv));
    ASSERT_EQ(iv, -100);

    double dv;
    ASSERT_TRUE(sparrow::ToNumber("3.14", &dv));
    ASSERT_GT(dv, 3.13);
    ASSERT_LT(dv, 3.15);

    ASSERT_TRUE(!sparrow::ToNumber<int>("", &iv));
    ASSERT_TRUE(!sparrow::ToNumber<int>("abc", &iv));
}

TEST(StrTest, ToString) {
    ASSERT_EQ(sparrow::ToString(42), "42");
    ASSERT_EQ(sparrow::ToString(std::string("hello")), "hello");
}

RUN_ALL_TESTS()
