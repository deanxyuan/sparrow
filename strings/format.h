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

#ifndef SPARROW_STRINGS_FORMAT_H_
#define SPARROW_STRINGS_FORMAT_H_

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

template <typename T>
inline void __str_cat(std::stringstream &ss, T value) {
    ss << value;
}

template <typename T, typename... ARGS>
inline void __str_cat(std::stringstream &ss, T value, ARGS... args) {
    ss << value;
    __str_cat(ss, args...);
}

// __toupper()
//
// Returns the ASCII character, converting to upper-case if lower-case is
// passed. Note that characters values > 127 are simply returned.
char __toupper(unsigned char c);

// __tolower()
//
// Returns an ASCII character, converting to lowercase if uppercase is
// passed. Note that character values > 127 are simply returned.
char __tolower(unsigned char c);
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
    std::stringstream ss;
    internal::__format_printf(ss, format, std::forward<ARGS>(args)...);
    return ss.str();
}

// StrCat()
//
// Appends argument list to the destination string.
// Just like 'strcat'
//
template <typename... ARGS>
inline std::string StrCat(const std::string &dest, ARGS... args) {
    std::stringstream ss;
    internal::__str_cat(ss, dest, std::forward<ARGS>(args)...);
    return ss.str();
}

// Just like 'printf'. If an encoding error occurs, a empty string is returned.
std::string Asprintf(const char *format, ...);

// Convert lowercase letter to uppercase
std::string ToUpper(const std::string &input);

// Convert uppercase letter to lowercase
std::string ToLower(const std::string &input);

} // namespace sparrow
#endif // SPARROW_STRINGS_FORMAT_H_
