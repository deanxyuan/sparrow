//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#include "test/util/testutil.h"
#include "sparrow/config.h"

TEST(IniIniConfigTest, ParseBasic) {
    sp::IniConfig cfg;
    ASSERT_TRUE(cfg.ParseString("[server]\nhost=localhost\nport=8080\n[log]\nlevel=debug"));

    ASSERT_EQ(cfg.GetString("server", "host"), "localhost");
    ASSERT_EQ(cfg.GetInt("server", "port"), 8080);
    ASSERT_EQ(cfg.GetString("log", "level"), "debug");
}

TEST(IniIniConfigTest, DefaultValue) {
    sp::IniConfig cfg;
    ASSERT_TRUE(cfg.ParseString("[a]\nx=1"));
    ASSERT_EQ(cfg.GetString("a", "missing", "def"), "def");
    ASSERT_EQ(cfg.GetInt("a", "missing", 99), 99);
    ASSERT_EQ(cfg.GetDouble("a", "missing", 3.14), 3.14);
}

TEST(IniIniConfigTest, Comments) {
    sp::IniConfig cfg;
    ASSERT_TRUE(cfg.ParseString("[db]\n; this is a comment\nhost=localhost # inline\nport=5432"));
    ASSERT_EQ(cfg.GetString("db", "host"), "localhost");
    ASSERT_EQ(cfg.GetInt("db", "port"), 5432);
}

TEST(IniIniConfigTest, Bool) {
    sp::IniConfig cfg;
    ASSERT_TRUE(cfg.ParseString("[f]\nenabled=true\ndisabled=false\nyes=yes\nno=no\none=1\nzero=0"));
    ASSERT_TRUE(cfg.GetBool("f", "enabled"));
    ASSERT_TRUE(!cfg.GetBool("f", "disabled"));
    ASSERT_TRUE(cfg.GetBool("f", "yes"));
    ASSERT_TRUE(!cfg.GetBool("f", "no"));
    ASSERT_TRUE(cfg.GetBool("f", "one"));
    ASSERT_TRUE(!cfg.GetBool("f", "zero"));
}

TEST(IniIniConfigTest, TrimValues) {
    sp::IniConfig cfg;
    ASSERT_TRUE(cfg.ParseString("[s]\nkey =  value with spaces  "));
    ASSERT_EQ(cfg.GetString("s", "key"), "value with spaces");
}

TEST(IniIniConfigTest, HasSectionAndKey) {
    sp::IniConfig cfg;
    ASSERT_TRUE(cfg.ParseString("[a]\nx=1\n[a]\ny=2"));
    ASSERT_TRUE(cfg.HasSection("a"));
    ASSERT_TRUE(cfg.HasKey("a", "x"));
    ASSERT_TRUE(cfg.HasKey("a", "y"));
    ASSERT_TRUE(!cfg.HasSection("b"));
    ASSERT_TRUE(!cfg.HasKey("a", "z"));
}

TEST(IniIniConfigTest, SectionsAndKeys) {
    sp::IniConfig cfg;
    ASSERT_TRUE(cfg.ParseString("[a]\nx=1\ny=2\n[b]\nz=3"));
    auto sections = cfg.Sections();
    ASSERT_EQ(sections.size(), 2u);
    auto keys = cfg.Keys("a");
    ASSERT_EQ(keys.size(), 2u);
}

TEST(IniIniConfigTest, GlobalSection) {
    sp::IniConfig cfg;
    ASSERT_TRUE(cfg.ParseString("x=1\ny=2\n[section]\nz=3"));
    ASSERT_EQ(cfg.GetInt("", "x"), 1);
    ASSERT_EQ(cfg.GetInt("", "y"), 2);
}

TEST(IniIniConfigTest, ParseError) {
    std::string err;
    sp::IniConfig cfg;
    ASSERT_TRUE(!cfg.ParseString("[bad", &err));
    ASSERT_NE(err.find("missing closing"), std::string::npos);
}

TEST(IniIniConfigTest, IntAndDouble) {
    sp::IniConfig cfg;
    ASSERT_TRUE(cfg.ParseString("[n]\nint_val=-42\ndouble_val=3.14159"));
    ASSERT_EQ(cfg.GetInt("n", "int_val"), -42);
    ASSERT_GT(cfg.GetDouble("n", "double_val"), 3.14);
    ASSERT_LT(cfg.GetDouble("n", "double_val"), 3.15);
}

RUN_ALL_TESTS()
