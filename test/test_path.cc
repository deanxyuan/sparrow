//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#include "test/util/testutil.h"
#include "sparrow/path.h"

#include <string>

using namespace sp::path;

namespace {

// Build a path with the platform separator (for Join/Normalize output).
std::string P(const std::string& a, const std::string& b) {
    return a + kSep + b;
}

// Build a path using forward slash (for Dirname/Basename input -- IsSep
// accepts '/' on all platforms, and the output preserves the input form).
std::string F(const std::string& a, const std::string& b) {
    return a + "/" + b;
}

}  // namespace

TEST(PathTest, Join) {
    ASSERT_EQ(Join("foo", "bar"), P("foo", "bar"));
    ASSERT_EQ(Join("foo/", "bar"), "foo/bar");
    ASSERT_EQ(Join("foo", "/bar"), "/bar");
    ASSERT_EQ(Join("", "bar"), "bar");
    ASSERT_EQ(Join("foo", ""), "foo");
}

TEST(PathTest, Dirname) {
    ASSERT_EQ(Dirname(F("foo", "bar/baz.txt")), F("foo", "bar"));
    ASSERT_EQ(Dirname(F("foo/bar", "")), "foo");
    ASSERT_EQ(Dirname("foo.txt"), ".");
    ASSERT_EQ(Dirname("/"), "/");
}

TEST(PathTest, Basename) {
    ASSERT_EQ(Basename(F("foo/bar", "baz.txt")), "baz.txt");
    ASSERT_EQ(Basename(F("foo/bar", "baz.txt"), true), "baz");
    ASSERT_EQ(Basename(F("foo/bar", "")), "bar");
    ASSERT_EQ(Basename(""), "");
}

TEST(PathTest, Extension) {
    ASSERT_EQ(Extension(F("foo/bar", "baz.txt")), ".txt");
    ASSERT_EQ(Extension(F("foo/bar", "baz")), "");
    ASSERT_EQ(Extension(F("foo/bar", ".hidden")), "");
    ASSERT_EQ(Extension(F("foo/bar", "file.tar.gz")), ".gz");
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
    ASSERT_EQ(Normalize("foo/bar/./baz"),
              std::string("foo") + kSep + "bar" + kSep + "baz");
    ASSERT_EQ(Normalize("foo/bar/../baz"),
              std::string("foo") + kSep + "baz");
    ASSERT_EQ(Normalize("foo/../../bar"),
              std::string("..") + kSep + "bar");
    ASSERT_EQ(Normalize("/foo/../bar"),
              std::string("") + kSep + "bar");
    ASSERT_EQ(Normalize(""), ".");
    ASSERT_EQ(Normalize("."), ".");
    ASSERT_EQ(Normalize("foo///bar"),
              std::string("foo") + kSep + "bar");
}

RUN_ALL_TESTS()
