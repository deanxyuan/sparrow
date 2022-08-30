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

#ifndef SPARROW_STRINGS_HEX_H_
#define SPARROW_STRINGS_HEX_H_

#include <string>

namespace sparrow {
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
#endif // SPARROW_STRINGS_HEX_H_
