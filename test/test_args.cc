//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#include "test/util/testutil.h"
#include "sparrow/args.h"

TEST(ArgsTest, IntOption) {
    sparrow::Args args("test");
    int& port = args.Int("--port", 8080, "listen port");
    ASSERT_EQ(port, 8080);

    const char* argv[] = {"test", "--port=9090"};
    ASSERT_TRUE(args.Parse(2, const_cast<char**>(argv)));
    ASSERT_EQ(port, 9090);
}

TEST(ArgsTest, StringOption) {
    sparrow::Args args("test");
    std::string& host = args.String("--host", "0.0.0.0", "bind addr");
    ASSERT_EQ(host, "0.0.0.0");

    const char* argv[] = {"test", "--host=1.2.3.4"};
    ASSERT_TRUE(args.Parse(2, const_cast<char**>(argv)));
    ASSERT_EQ(host, "1.2.3.4");
}

TEST(ArgsTest, FlagOption) {
    sparrow::Args args("test");
    bool& verbose = args.Flag("--verbose", "verbose output");
    ASSERT_TRUE(!verbose);

    const char* argv[] = {"test", "--verbose"};
    ASSERT_TRUE(args.Parse(2, const_cast<char**>(argv)));
    ASSERT_TRUE(verbose);
}

TEST(ArgsTest, SpaceSeparated) {
    sparrow::Args args("test");
    int& port = args.Int("--port", 0, "");
    std::string& host = args.String("--host", "", "");

    const char* argv[] = {"test", "--port", "1234", "--host", "example.com"};
    ASSERT_TRUE(args.Parse(5, const_cast<char**>(argv)));
    ASSERT_EQ(port, 1234);
    ASSERT_EQ(host, "example.com");
}

TEST(ArgsTest, RestArgs) {
    sparrow::Args args("test");
    int& port = args.Int("--port", 0, "");

    const char* argv[] = {"test", "file1.txt", "--port=100", "file2.txt"};
    ASSERT_TRUE(args.Parse(4, const_cast<char**>(argv)));
    ASSERT_EQ(port, 100);
    ASSERT_EQ(args.Rest().size(), 2u);
    ASSERT_EQ(args.Rest()[0], "file1.txt");
    ASSERT_EQ(args.Rest()[1], "file2.txt");
}

TEST(ArgsTest, HelpFlag) {
    sparrow::Args args("test");
    const char* argv[] = {"test", "--help"};
    ASSERT_TRUE(!args.Parse(2, const_cast<char**>(argv)));
}

TEST(ArgsTest, HelpText) {
    sparrow::Args args("My test program");
    args.Int("--port", 8080, "listen port");
    args.String("--host", "localhost", "bind host");
    args.Flag("--verbose", "verbose mode");
    std::string help = args.Help();
    ASSERT_NE(help.find("--port"), std::string::npos);
    ASSERT_NE(help.find("--host"), std::string::npos);
    ASSERT_NE(help.find("--verbose"), std::string::npos);
    ASSERT_NE(help.find("My test program"), std::string::npos);
}

TEST(ArgsTest, Program) {
    sparrow::Args args("test");
    const char* argv[] = {"myprogram", "--port=100"};
    ASSERT_TRUE(args.Parse(2, const_cast<char**>(argv)));
    ASSERT_EQ(args.Program(), "myprogram");
}

RUN_ALL_TESTS()
