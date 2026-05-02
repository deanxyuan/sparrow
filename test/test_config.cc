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
#include "sparrow/config.h"

TEST(ConfigTest, ParseBasic) {
    sparrow::Config cfg;
    ASSERT_TRUE(cfg.ParseString("[server]\nhost=localhost\nport=8080\n[log]\nlevel=debug"));

    ASSERT_EQ(cfg.GetString("server", "host"), "localhost");
    ASSERT_EQ(cfg.GetInt("server", "port"), 8080);
    ASSERT_EQ(cfg.GetString("log", "level"), "debug");
}

TEST(ConfigTest, DefaultValue) {
    sparrow::Config cfg;
    ASSERT_TRUE(cfg.ParseString("[a]\nx=1"));
    ASSERT_EQ(cfg.GetString("a", "missing", "def"), "def");
    ASSERT_EQ(cfg.GetInt("a", "missing", 99), 99);
    ASSERT_EQ(cfg.GetDouble("a", "missing", 3.14), 3.14);
}

TEST(ConfigTest, Comments) {
    sparrow::Config cfg;
    ASSERT_TRUE(cfg.ParseString("[db]\n; this is a comment\nhost=localhost # inline\nport=5432"));
    ASSERT_EQ(cfg.GetString("db", "host"), "localhost");
    ASSERT_EQ(cfg.GetInt("db", "port"), 5432);
}

TEST(ConfigTest, Bool) {
    sparrow::Config cfg;
    ASSERT_TRUE(cfg.ParseString("[f]\nenabled=true\ndisabled=false\nyes=yes\nno=no\none=1\nzero=0"));
    ASSERT_TRUE(cfg.GetBool("f", "enabled"));
    ASSERT_TRUE(!cfg.GetBool("f", "disabled"));
    ASSERT_TRUE(cfg.GetBool("f", "yes"));
    ASSERT_TRUE(!cfg.GetBool("f", "no"));
    ASSERT_TRUE(cfg.GetBool("f", "one"));
    ASSERT_TRUE(!cfg.GetBool("f", "zero"));
}

TEST(ConfigTest, TrimValues) {
    sparrow::Config cfg;
    ASSERT_TRUE(cfg.ParseString("[s]\nkey =  value with spaces  "));
    ASSERT_EQ(cfg.GetString("s", "key"), "value with spaces");
}

TEST(ConfigTest, HasSectionAndKey) {
    sparrow::Config cfg;
    ASSERT_TRUE(cfg.ParseString("[a]\nx=1\n[a]\ny=2"));
    ASSERT_TRUE(cfg.HasSection("a"));
    ASSERT_TRUE(cfg.HasKey("a", "x"));
    ASSERT_TRUE(cfg.HasKey("a", "y"));
    ASSERT_TRUE(!cfg.HasSection("b"));
    ASSERT_TRUE(!cfg.HasKey("a", "z"));
}

TEST(ConfigTest, SectionsAndKeys) {
    sparrow::Config cfg;
    ASSERT_TRUE(cfg.ParseString("[a]\nx=1\ny=2\n[b]\nz=3"));
    auto sections = cfg.Sections();
    ASSERT_EQ(sections.size(), 2u);
    auto keys = cfg.Keys("a");
    ASSERT_EQ(keys.size(), 2u);
}

TEST(ConfigTest, GlobalSection) {
    sparrow::Config cfg;
    ASSERT_TRUE(cfg.ParseString("x=1\ny=2\n[section]\nz=3"));
    ASSERT_EQ(cfg.GetInt("", "x"), 1);
    ASSERT_EQ(cfg.GetInt("", "y"), 2);
}

TEST(ConfigTest, ParseError) {
    std::string err;
    sparrow::Config cfg;
    ASSERT_TRUE(!cfg.ParseString("[bad", &err));
    ASSERT_NE(err.find("missing closing"), std::string::npos);
}

TEST(ConfigTest, IntAndDouble) {
    sparrow::Config cfg;
    ASSERT_TRUE(cfg.ParseString("[n]\nint_val=-42\ndouble_val=3.14159"));
    ASSERT_EQ(cfg.GetInt("n", "int_val"), -42);
    ASSERT_GT(cfg.GetDouble("n", "double_val"), 3.14);
    ASSERT_LT(cfg.GetDouble("n", "double_val"), 3.15);
}

RUN_ALL_TESTS()
