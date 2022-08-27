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
#include "strings/str_format.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include <algorithm>

namespace sparrow {

std::string Asprintf(const char *format, ...) {
    va_list args;
    int ret;
    size_t strp_buflen;

#ifdef _WIN32

    /* Determine the length. */
    va_start(args, format);
    ret = _vscprintf(format, args);
    va_end(args);
    if (ret < 0) {
        return std::string();
    }

    /* Allocate a new buffer, with space for the NUL terminator. */
    strp_buflen = static_cast<size_t>(ret) + 1;
    std::string text(strp_buflen, '\0');

    /* Print to the buffer. */
    va_start(args, format);
    vsnprintf_s(&text[0], strp_buflen, _TRUNCATE, format, args);

#else

    char buf[128];

    /* Use a constant-sized buffer to determine the length. */
    va_start(args, format);
    ret = vsnprintf(buf, sizeof(buf), format, args);
    va_end(args);
    if (ret < 0) {
        return std::string();
    }

    /* Return early if we have all the bytes. */
    if (static_cast<size_t>(ret) <= sizeof(buf)) {
        return std::string(buf, ret);
    }

    /* Allocate a new buffer, with space for the NUL terminator. */
    strp_buflen = static_cast<size_t>(ret) + 1;
    std::string text(strp_buflen, '\0');

    /* Try again using the larger buffer. */
    va_start(args, format);
    vsnprintf(&text[0], strp_buflen, format, args);

#endif

    va_end(args);
    text.pop_back();
    return text;
}

std::string ToUpper(const std::string &input) {
    std::string result(input.size(), '\0');
    std::transform(input.begin(), input.end(), result.begin(), ::toupper);
    return result;
}

std::string ToLower(const std::string &input) {
    std::string result(input.size(), '\0');
    std::transform(input.begin(), input.end(), result.begin(), ::tolower);
    return result;
}

} // namespace sparrow
