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
#include "sparrow/path.h"

using namespace sparrow::path;

TEST(PathTest, Join) {
    ASSERT_EQ(Join("foo", "bar"), "foo/bar");
    ASSERT_EQ(Join("foo/", "bar"), "foo/bar");
    ASSERT_EQ(Join("foo", "/bar"), "/bar");
    ASSERT_EQ(Join("", "bar"), "bar");
    ASSERT_EQ(Join("foo", ""), "foo");
}

TEST(PathTest, Dirname) {
    ASSERT_EQ(Dirname("/foo/bar/baz.txt"), "/foo/bar");
    ASSERT_EQ(Dirname("/foo/bar/"), "/foo");
    ASSERT_EQ(Dirname("foo.txt"), ".");
    ASSERT_EQ(Dirname("/"), "/");
}

TEST(PathTest, Basename) {
    ASSERT_EQ(Basename("/foo/bar/baz.txt"), "baz.txt");
    ASSERT_EQ(Basename("/foo/bar/baz.txt", true), "baz");
    ASSERT_EQ(Basename("/foo/bar/"), "bar");
    ASSERT_EQ(Basename(""), "");
}

TEST(PathTest, Extension) {
    ASSERT_EQ(Extension("/foo/bar/baz.txt"), ".txt");
    ASSERT_EQ(Extension("/foo/bar/baz"), "");
    ASSERT_EQ(Extension("/foo/bar/.hidden"), "");
    ASSERT_EQ(Extension("/foo/bar/file.tar.gz"), ".gz");
}

TEST(PathTest, IsAbsolute) {
    ASSERT_TRUE(IsAbsolute("/foo/bar"));
    ASSERT_TRUE(!IsAbsolute("foo/bar"));
    ASSERT_TRUE(!IsAbsolute(""));
}

TEST(PathTest, IsRoot) {
    ASSERT_TRUE(IsRoot("/"));
    ASSERT_TRUE(!IsRoot("/foo"));
}

TEST(PathTest, Normalize) {
    ASSERT_EQ(Normalize("foo/bar/./baz"), "foo/bar/baz");
    ASSERT_EQ(Normalize("foo/bar/../baz"), "foo/baz");
    ASSERT_EQ(Normalize("foo/../../bar"), "../bar");
    ASSERT_EQ(Normalize("/foo/../bar"), "/bar");
    ASSERT_EQ(Normalize(""), ".");
    ASSERT_EQ(Normalize("."), ".");
    ASSERT_EQ(Normalize("foo///bar"), "foo/bar");
}

RUN_ALL_TESTS()
