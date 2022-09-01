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

#include "sparrow/strings.h"

namespace sparrow {
namespace {
unsigned char __hex_char_to_int(char c) {
    int retval = 0;
    if (c >= '0' && c <= '9') {
        retval = c - '0';
    } else if (c >= 'A' && c <= 'F') {
        retval = c - 'A' + 10;
    } else if (c >= 'a' && c <= 'f') {
        retval = c - 'a' + 10;
    } else {
        abort();
    }
    return static_cast<unsigned char>(retval);
}

void __hex_encode_byte(unsigned char input, char output[2], const char *alphabet) {

    char *res = output;
    char *ptr = res + 2;

    for (int i = 0; i < 2; i++) {
        *(--ptr) = alphabet[input & 0x0f];
        input >>= 4;
    }
}

char __hex_decode_byte(const char input[2]) {

    const char *value = input;

    int res = 0;

    for (int i = 0; i < 2; i++) {
        res <<= 4;
        res += __hex_char_to_int(*value);
        value++;
    }

    return static_cast<char>(res);
}

int __hex_encode_upper(const char *input, int input_size, char *output) {
    int i = 0;

    while (i < input_size) {
        __hex_encode_byte(input[i], &output[i * 2], "0123456789ABCDEF");
        i++;
    }

    return i * 2;
}

int __hex_encode_lower(const char *input, int input_size, char *output) {
    int i = 0;

    while (i < input_size) {
        __hex_encode_byte(input[i], &output[i * 2], "0123456789abcdef");
        i++;
    }

    return i * 2;
}
} // namespace

namespace internal {
int __hex_encode(const char *input, int input_size, char *output, bool upper_case) {
    return upper_case ? __hex_encode_upper(input, input_size, output)
                      : __hex_encode_lower(input, input_size, output);
}

int __hex_decode(const char *input, int input_size, char *output) {
    int i = 0, count = input_size / 2;

    while (i < count) {
        output[i] = __hex_decode_byte(&input[i * 2]);
        i++;
    }

    return i;
}
} // namespace internal
} // namespace sparrow
