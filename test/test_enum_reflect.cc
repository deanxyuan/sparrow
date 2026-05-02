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
#include "sparrow/enum_reflect.h"

SPARROW_ENUM3(Color, Red, Green, Blue)
SPARROW_ENUM4(Status, Ok, NotFound, InternalError, Timeout)

TEST(EnumReflectTest, ToString) {
    ASSERT_EQ(ColorToString(Color::Red), std::string("Red"));
    ASSERT_EQ(ColorToString(Color::Green), std::string("Green"));
    ASSERT_EQ(ColorToString(Color::Blue), std::string("Blue"));
}

TEST(EnumReflectTest, FromString) {
    ASSERT_TRUE(StringToColor("Red") == Color::Red);
    ASSERT_TRUE(StringToColor("Green") == Color::Green);
    ASSERT_TRUE(StringToColor("Blue") == Color::Blue);
    ASSERT_TRUE(StringToColor("Unknown") == static_cast<Color>(0));
}

TEST(EnumReflectTest, Values) {
    auto values = ColorValues();
    ASSERT_EQ(values.size(), 3u);
    ASSERT_TRUE(values[0] == Color::Red);
    ASSERT_TRUE(values[1] == Color::Green);
    ASSERT_TRUE(values[2] == Color::Blue);
}

TEST(EnumReflectTest, Count) {
    ASSERT_EQ(ColorCount(), 3u);
    ASSERT_EQ(StatusCount(), 4u);
}

TEST(EnumReflectTest, SecondEnum) {
    ASSERT_EQ(StatusToString(Status::Ok), std::string("Ok"));
    ASSERT_EQ(StatusToString(Status::NotFound), std::string("NotFound"));
    ASSERT_EQ(StatusToString(Status::InternalError), std::string("InternalError"));
    ASSERT_TRUE(StringToStatus("NotFound") == Status::NotFound);
    ASSERT_TRUE(StringToStatus("Timeout") == Status::Timeout);
}

RUN_ALL_TESTS()
