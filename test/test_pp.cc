//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#include "test/util/testutil.h"
#include "sparrow/pp.h"

#include <string>

// ---- Helpers for REPEAT ----

#define SUM_Z(z, data) data += z;
#define STR_CAT(z, data) data += std::to_string(z) + ",";

// ---- Helpers for ENUM ----

#define ENUM_VAL(z, data) z

TEST(PP, Inc) {
    ASSERT_EQ(SP_PP_INC(0), 1);
    ASSERT_EQ(SP_PP_INC(1), 2);
    ASSERT_EQ(SP_PP_INC(42), 43);
    ASSERT_EQ(SP_PP_INC(127), 128);
}

TEST(PP, Dec) {
    ASSERT_EQ(SP_PP_DEC(1), 0);
    ASSERT_EQ(SP_PP_DEC(2), 1);
    ASSERT_EQ(SP_PP_DEC(42), 41);
    ASSERT_EQ(SP_PP_DEC(128), 127);
    ASSERT_EQ(SP_PP_DEC(0), 0);
}

TEST(PP, Bool) {
    ASSERT_EQ(SP_PP_BOOL(0), 0);
    ASSERT_EQ(SP_PP_BOOL(1), 1);
    ASSERT_EQ(SP_PP_BOOL(42), 1);
    ASSERT_EQ(SP_PP_BOOL(128), 1);
}

TEST(PP, If) {
    int x = SP_PP_IF(1, 42, 99);
    ASSERT_EQ(x, 42);
    int y = SP_PP_IF(0, 42, 99);
    ASSERT_EQ(y, 99);
}

TEST(PP, Repeat) {
    int sum = 0;
    SP_PP_REPEAT(0, SUM_Z, sum);
    ASSERT_EQ(sum, 0);

    SP_PP_REPEAT(5, SUM_Z, sum);
    ASSERT_EQ(sum, 0 + 1 + 2 + 3 + 4);  // 10

    SP_PP_REPEAT(10, SUM_Z, sum);
    ASSERT_EQ(sum, 10 + 0 + 1 + 2 + 3 + 4 + 5 + 6 + 7 + 8 + 9);  // 55
}

TEST(PP, RepeatString) {
    std::string s;
    SP_PP_REPEAT(3, STR_CAT, s);
    ASSERT_EQ(s, "0,1,2,");
}

TEST(PP, Enum) {
    int arr[] = {SP_PP_ENUM(5, ENUM_VAL, _)};
    ASSERT_EQ(sizeof(arr) / sizeof(arr[0]), 5u);
    ASSERT_EQ(arr[0], 0);
    ASSERT_EQ(arr[1], 1);
    ASSERT_EQ(arr[4], 4);
}

// ENUM_PARAMS: for template parameters (prefix + number)
// SP_PP_ENUM_PARAMS(4, typename T) -> typename T0, typename T1, typename T2, typename T3
template <SP_PP_ENUM_PARAMS(4, typename T)>
struct Tuple4 {};

TEST(PP, EnumParams) {
    Tuple4<int, double, char, long> t;
    (void)t;  // just verify it compiles
    ASSERT_TRUE(true);
}

TEST(PP, EnumBinaryParams) {
    // Used in lambda to create 3 parameters
    auto f = [](SP_PP_ENUM_BINARY_PARAMS(3, int, x)) {
        return (x0 + x1 + x2);
    };
    ASSERT_EQ(f(10, 20, 30), 60);
}

TEST(PP, Limit128) {
    // Verify limit works: repeat 128 times
    int sum = 0;
    SP_PP_REPEAT(128, SUM_Z, sum);
    ASSERT_EQ(sum, 128 * 127 / 2);  // sum of 0..127

    // ENUM at limit
    int big[] = {SP_PP_ENUM(128, ENUM_VAL, _)};
    ASSERT_EQ(sizeof(big) / sizeof(big[0]), 128u);
    ASSERT_EQ(big[0], 0);
    ASSERT_EQ(big[127], 127);
}

RUN_ALL_TESTS()
