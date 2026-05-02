//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#include "test/util/testutil.h"
#include "sparrow/json.h"

#include <string>

TEST(Json, DefaultIsNull) {
    sp::Json j;
    ASSERT_TRUE(j.IsNull());
}

TEST(Json, ParseNull) {
    auto j = sp::Json::Parse("null");
    ASSERT_TRUE(j.IsNull());
}

TEST(Json, ParseBool) {
    auto j = sp::Json::Parse("true");
    ASSERT_TRUE(j.IsBool());
    ASSERT_EQ(j.AsBool(), true);

    auto j2 = sp::Json::Parse("false");
    ASSERT_TRUE(j2.IsBool());
    ASSERT_EQ(j2.AsBool(), false);
}

TEST(Json, ParseInt) {
    auto j = sp::Json::Parse("42");
    ASSERT_TRUE(j.IsInt());
    ASSERT_EQ(j.AsInt(), 42);
}

TEST(Json, ParseNumber) {
    auto j = sp::Json::Parse("3.14");
    ASSERT_TRUE(j.IsNumber());
}

TEST(Json, ParseString) {
    auto j = sp::Json::Parse("\"hello\"");
    ASSERT_TRUE(j.IsString());
    ASSERT_EQ(j.AsString(), "hello");
}

TEST(Json, ParseArray) {
    auto j = sp::Json::Parse("[1, 2, 3]");
    ASSERT_TRUE(j.IsArray());
    ASSERT_EQ(j.Size(), 3u);
    ASSERT_EQ(j[0].AsInt(), 1);
    ASSERT_EQ(j[1].AsInt(), 2);
    ASSERT_EQ(j[2].AsInt(), 3);
}

TEST(Json, ParseObject) {
    auto j = sp::Json::Parse("{\"a\":1, \"b\":\"x\"}");
    ASSERT_TRUE(j.IsObject());
    ASSERT_EQ(j.Size(), 2u);
    ASSERT_TRUE(j.Has("a"));
    ASSERT_EQ(j["a"].AsInt(), 1);
    ASSERT_EQ(j["b"].AsString(), "x");
}

TEST(Json, NestedObject) {
    auto j = sp::Json::Parse("{\"x\":{\"y\":[1,2]}}");
    ASSERT_TRUE(j["x"].IsObject());
    ASSERT_TRUE(j["x"]["y"].IsArray());
    ASSERT_EQ(j["x"]["y"][0].AsInt(), 1);
}

TEST(Json, DumpRoundtrip) {
    auto j = sp::Json::Parse("{\"a\":1,\"b\":\"hello\"}");
    std::string s = j.Dump();
    auto j2 = sp::Json::Parse(s);
    ASSERT_EQ(j2["a"].AsInt(), 1);
    ASSERT_EQ(j2["b"].AsString(), "hello");
}

TEST(Json, BuildArray) {
    auto arr = sp::Json::Array();
    arr.Push(sp::Json::Int(10));
    arr.Push(sp::Json::String("hi"));
    ASSERT_EQ(arr.Size(), 2u);
    ASSERT_EQ(arr[0].AsInt(), 10);
    ASSERT_EQ(arr[1].AsString(), "hi");
}

TEST(Json, BuildObject) {
    auto obj = sp::Json::Object();
    obj.Set("name", sp::Json::String("test"));
    obj.Set("count", sp::Json::Int(99));
    ASSERT_TRUE(obj.Has("name"));
    ASSERT_EQ(obj["name"].AsString(), "test");
    ASSERT_EQ(obj["count"].AsInt(), 99);
}

TEST(Json, MissingKeyReturnsNull) {
    auto j = sp::Json::Parse("{\"a\":1}");
    auto v = j["nope"];
    ASSERT_TRUE(v.IsNull());
}

TEST(Json, OutOfBoundsReturnsNull) {
    auto j = sp::Json::Parse("[1]");
    auto v = j[99];
    ASSERT_TRUE(v.IsNull());
}

TEST(Json, DefaultValues) {
    auto j = sp::Json::Parse("{\"a\": 42}");
    ASSERT_EQ(j["a"].AsString("fallback"), "fallback");  // wrong type
    ASSERT_EQ(j["nope"].AsInt(99), 99);                   // missing key
    ASSERT_EQ(j["a"].AsInt(0), 42);                       // correct type
}

TEST(Json, CopyIndependence) {
    auto a = sp::Json::Object();
    a.Set("x", sp::Json::Int(1));

    auto b = a;  // deep copy
    b.Set("x", sp::Json::Int(2));

    ASSERT_EQ(a["x"].AsInt(), 1);  // a unchanged
    ASSERT_EQ(b["x"].AsInt(), 2);  // b modified
}

TEST(Json, MoveSemantics) {
    auto a = sp::Json::Parse("{\"key\": 42}");
    auto b = std::move(a);
    ASSERT_EQ(b["key"].AsInt(), 42);
    ASSERT_TRUE(a.IsNull());  // moved-from is null
}

TEST(Json, IterateArray) {
    auto arr = sp::Json::Parse("[10, 20, 30]");
    int sum = 0;
    for (const auto& item : arr) {
        sum += static_cast<int>(item.AsInt());
    }
    ASSERT_EQ(sum, 60);
}

TEST(Json, IterateObject) {
    auto obj = sp::Json::Parse("{\"a\":1, \"b\":2, \"c\":3}");
    int sum = 0;
    int count = 0;
    for (const auto& item : obj) {
        sum += static_cast<int>(item.AsInt());
        ++count;
    }
    ASSERT_EQ(count, 3);
    ASSERT_EQ(sum, 6);
}

TEST(Json, ModifyArray) {
    auto arr = sp::Json::Parse("[1, 2]");
    arr.Push(sp::Json::Int(3));
    ASSERT_EQ(arr.Size(), 3u);
    ASSERT_EQ(arr[2].AsInt(), 3);
}

RUN_ALL_TESTS()
