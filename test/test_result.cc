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
#include "sparrow/result.h"

TEST(ResultTest, Ok) {
    auto r = sparrow::Result<int>::Ok(42);
    ASSERT_TRUE(r.IsOk());
    ASSERT_TRUE(!r.IsErr());
    ASSERT_EQ(r.Value(), 42);
    ASSERT_EQ(r.ValueOr(0), 42);
}

TEST(ResultTest, Err) {
    auto r = sparrow::Result<int>::Err("something went wrong");
    ASSERT_TRUE(r.IsErr());
    ASSERT_TRUE(!r.IsOk());
    ASSERT_EQ(r.Error(), "something went wrong");
    ASSERT_EQ(r.ValueOr(99), 99);
}

TEST(ResultTest, OrElse) {
    auto ok = sparrow::Result<int>::Ok(42);
    auto v = ok.OrElse([](const std::string&) {
        return sparrow::Result<int>::Ok(0);
    });
    ASSERT_EQ(v.Value(), 42);

    auto err = sparrow::Result<int>::Err("fail");
    auto recovered = err.OrElse([](const std::string& e) {
        ASSERT_EQ(e, "fail");
        return sparrow::Result<int>::Ok(100);
    });
    ASSERT_TRUE(recovered.IsOk());
    ASSERT_EQ(recovered.Value(), 100);
}

TEST(ResultTest, CustomErrorType) {
    auto r = sparrow::Result<double, int>::Ok(3.14);
    ASSERT_TRUE(r.IsOk());
    ASSERT_GT(r.Value(), 3.0);

    auto e = sparrow::Result<double, int>::Err(404);
    ASSERT_TRUE(e.IsErr());
    ASSERT_EQ(e.Error(), 404);
}

RUN_ALL_TESTS()
