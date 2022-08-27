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

#ifndef SPARROW_STRINGS_STR_FORMAT_H_
#define SPARROW_STRINGS_STR_FORMAT_H_

#include <string.h>

#include <string>
#include <sstream>

namespace sparrow {
namespace internal {

inline void __format_printf(std::stringstream &ss, const char *text) { ss << text; }

template <typename T, typename... ARGS>
inline void __format_printf(std::stringstream &ss, const char *format, T value, ARGS... args) {

    for (; *format != '\0'; format++) {
        if (*format == '{') {

            if (*(format + 1) == '\0') {
                break;
            }

            if (*(format + 1) == '}') {
                ss << value;
                __format_printf(ss, format + 2, args...);
                return;
            }
        }
        ss << *format;
    }
}
extern const char kToUpper[256];
extern const char kToLower[256];
} // namespace internal

// Format()
//
// Simple formatting output, return formatted string
//
// Example:
//
//   std::string s = Format("{} world{} {}", "Hello", '!', 123);
//   EXPECT_EQ(s, "Hello world! 123");
template <typename... ARGS>
inline std::string Format(const char *format, ARGS... args) {
    std::stringstream text;
    internal::__format_printf(text, format, std::forward<ARGS>(args)...);
    return text.str();
}

// just like function 'printf', if print fail return empty string
std::string Asprintf(const char *format, ...);

// Convert lowercase letter to uppercase
std::string ToUpper(const std::string &input);

// Convert uppercase letter to lowercase
std::string ToLower(const std::string &input);

// ToUpper()
//
// Returns the ASCII character, converting to upper-case if lower-case is
// passed. Note that characters values > 127 are simply returned.
inline char ascii_toupper(unsigned char c) { return internal::kToUpper[c]; }

// ToLower()
//
// Returns an ASCII character, converting to lowercase if uppercase is
// passed. Note that character values > 127 are simply returned.
inline char ascii_tolower(unsigned char c) { return internal::kToLower[c]; }
} // namespace sparrow
#endif // SPARROW_STRINGS_STR_FORMAT_H_
