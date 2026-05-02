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
#include "sparrow/url.h"

TEST(UrlTest, ParseFull) {
    auto url = sparrow::URL::Parse("https://example.com:8080/path/to?key=val#section");
    ASSERT_EQ(url.Scheme(), "https");
    ASSERT_EQ(url.Host(), "example.com");
    ASSERT_EQ(url.Port(), 8080);
    ASSERT_EQ(url.Path(), "/path/to");
    ASSERT_EQ(url.Query(), "key=val");
    ASSERT_EQ(url.Fragment(), "section");
}

TEST(UrlTest, ParseMinimal) {
    auto url = sparrow::URL::Parse("http://example.com");
    ASSERT_EQ(url.Scheme(), "http");
    ASSERT_EQ(url.Host(), "example.com");
    ASSERT_EQ(url.Port(), 0);
    ASSERT_EQ(url.Path(), "");
    ASSERT_EQ(url.Query(), "");
}

TEST(UrlTest, ParseNoScheme) {
    auto url = sparrow::URL::Parse("example.com/path");
    ASSERT_EQ(url.Scheme(), "");
    ASSERT_EQ(url.Host(), "example.com");
    ASSERT_EQ(url.Path(), "/path");
}

TEST(UrlTest, ToStringRoundtrip) {
    auto url = sparrow::URL::Parse("https://example.com:443/path?a=1&b=2#top");
    ASSERT_EQ(url.ToString(), "https://example.com:443/path?a=1&b=2#top");
}

TEST(UrlTest, QueryParams) {
    auto url = sparrow::URL::Parse("http://x.com/?a=1&b=2&c=");
    auto params = url.QueryParams();
    ASSERT_EQ(params.size(), 3u);
    ASSERT_EQ(params["a"], "1");
    ASSERT_EQ(params["b"], "2");
    ASSERT_EQ(params["c"], "");
}

TEST(UrlTest, UrlEncodeDecode) {
    std::string encoded = sparrow::UrlEncode("hello world & more");
    ASSERT_EQ(encoded, "hello+world+%26+more");
    ASSERT_EQ(sparrow::UrlDecode(encoded), "hello world & more");
}

TEST(UrlTest, UrlEncodeSafeChars) {
    std::string encoded = sparrow::UrlEncode("abc-_.~XYZ");
    ASSERT_EQ(encoded, "abc-_.~XYZ");
}

RUN_ALL_TESTS()
