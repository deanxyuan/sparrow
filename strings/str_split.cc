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

#include "strings/str_split.h"

#include <string.h>

#ifdef __GNUC__
#define STRTOKEN strtok_r
#else
#define STRTOKEN strtok_s
#endif

namespace sparrow {

int StrSplit(const std::string &origin, const std::string &delimiters,
             std::vector<std::string> *result) {

    auto input = origin;

    result->clear();

    if (input.empty()) return 0;

    char *next = NULL, *token = NULL;

    token = STRTOKEN(const_cast<char *>(input.data()), delimiters.data(), &next);

    while (token != NULL) {

        result->emplace_back(std::string(token));

        token = STRTOKEN(NULL, delimiters.data(), &next);
    }

    return static_cast<int>(result->size());
}

std::vector<std::string> StrSplit(const std::string &input, const std::string &delimiters) {
    std::vector<std::string> result;
    StrSplit(input, delimiters, &result);
    return result;
}

int StrSplit(const std::string &input, std::function<bool(char)> predicate,
             std::vector<std::string> *result) {

    result->clear();

    std::string s;

    for (char c : input) {
        if (predicate(c)) {
            if (!s.empty()) {
                result->emplace_back(s);
                s.clear();
            }
        } else {
            s.push_back(c);
        }
    }
    if (!s.empty()) {
        result->emplace_back(s);
    }
    return static_cast<int>(result->size());
}

std::vector<std::string> StrSplit(const std::string &input, std::function<bool(char)> predicate) {
    std::vector<std::string> result;
    StrSplit(input, predicate, &result);
    return result;
}

} // namespace sparrow

#undef STRTOKEN
