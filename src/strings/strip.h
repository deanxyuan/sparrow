//
// Copyright 2022 The Sparrow Authors.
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
//

#ifndef SPARROW_STRINGS_STRIP_H_
#define SPARROW_STRINGS_STRIP_H_

#include <string>

namespace sparrow {

bool StartsWith(const std::string &input, const std::string &prefix);
bool EndsWith(const std::string &input, const std::string &suffix);

// StripPrefix()
//
// Returns a string with the prefix removed
std::string StripPrefix(const std::string &input, const std::string &prefix);

// StripSuffix()
//
// Returns a string with the suffix removed
std::string StripSuffix(const std::string &input, const std::string &suffix);

// ConsumePrefix()
//
// Strips the prefix, if found, from the start of `input`.
// If the operation succeeded, `true` is returned.  If not,
// `false` is returned and `input` is not modified.
//
// Example:
//
//   std::string input("abc");
//   EXPECT_TRUE(ConsumePrefix(&input, "a"));
//   EXPECT_EQ(input, "bc");
bool ConsumePrefix(std::string *input, const std::string &prefix);

// ConsumeSuffix()
//
// Strips the suffix, if found, from the end of `input`.
// If the operation succeeded, `true` is returned.  If not,
// `false` is returned and `input` is not modified.
//
// Example:
//
//   std::string input("abcdef");
//   EXPECT_TRUE(ConsumeSuffix(&input, "def"));
//   EXPECT_EQ(input, "abc");
bool ConsumeSuffix(std::string *input, const std::string &suffix);

// StringTrim()
//
// Returns a string has been removed all leading and
// trailing spaces from the input.
std::string StrTrim(const std::string &input);

// StrTrim()
//
// Remove all leading and trailing spaces from the input.
// The input sequence is modified in-place.
inline void Trim(std::string &input) {
    auto result = StrTrim(input);
    std::swap(input, result);
}

} // namespace sparrow
#endif // SPARROW_STRINGS_STRIP_H_
