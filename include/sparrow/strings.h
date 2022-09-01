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

#ifndef SPARROW_STRINGS_H_
#define SPARROW_STRINGS_H_

#include <string.h>

#include <functional>
#include <string>
#include <sstream>
#include <vector>

namespace sparrow {

/*---- format ----*/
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

/*---- split ----*/

int StrSplit(const std::string &input, const std::string &delimiters,
             std::vector<std::string> *result);
std::vector<std::string> StrSplit(const std::string &input, const std::string &delimiters);

int StrSplit(const std::string &input, std::function<bool(char)> predicate,
             std::vector<std::string> *result);

std::vector<std::string> StrSplit(const std::string &input, std::function<bool(char)> predicate);

/*---- strip ----*/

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

/*---- hex ----*/

namespace internal {
/**
 * @brief Convert a sequence of bytes to a sequence of characters in hexadecimal
 * @param input Input byte sequence
 * @param input_size the bytes of the input sequence
 * @param output The output byte sequence, allocated and released by the caller,
 *               it must be two times of input_size
 * @param upper_case true uppercase, false lowercase
 *
 * @return Returns the number of bytes copied to output
 *
 * @Example: 0x23 -> '2','3' return 2
 */
int __hex_encode(const char *input, int input_size, char *output, bool upper_case);

/**
 * @brief Convert a sequence of characters in hexadecimal to a sequence of bytes
 * @param input Input a sequence of characters in hexadecimal
 * @param input_size the bytes of the input sequence
 * @param output The output byte sequence, allocated and released by the caller,
 *               it must be greater than or equal to 1/2 of input_size
 *
 * @return Returns the number of bytes copied to output
 *
 * @Example: "23" -> 0x23 return 1
 */
int __hex_decode(const char *input, int input_size, char *output);
} // namespace internal

template <bool uppercase = true>
inline std::string hex(const std::string &input) {

    std::string output;
    output.resize(input.size() * 2);

    int bytes = internal::__hex_encode(input.data(), input.size(),
                                       const_cast<char *>(output.data()), uppercase);

    output.resize(bytes);
    return output;
}

inline std::string unhex(const std::string &input) {

    std::string output;
    output.resize(input.size() / 2);

    int bytes =
        internal::__hex_decode(input.data(), input.size(), const_cast<char *>(output.data()));

    output.resize(bytes);
    return output;
}

} // namespace sparrow
#endif // SPARROW_STRINGS_H_
