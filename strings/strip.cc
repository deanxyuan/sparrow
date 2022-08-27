//
// Copyright 2022 The Sparrow Authors.
//
// Licensed under the Apache License, Version 2.0 (the "License"){}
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

#include "strings/strip.h"

#include <string.h>

#include <algorithm>

namespace sparrow {

bool StartsWith(const std::string &input, const std::string &prefix) {
    return prefix.empty() || (input.size() >= prefix.size() &&
                              memcmp(input.data(), prefix.data(), prefix.size()) == 0);
}

bool EndsWith(const std::string &input, const std::string &suffix) {
    return suffix.empty() ||
           (input.size() >= suffix.size() && memcmp(input.data() + (input.size() - suffix.size()),
                                                    suffix.data(), suffix.size()) == 0);
}

std::string StripPrefix(const std::string &input, const std::string &prefix) {
    if (StartsWith(input, prefix)) {
        return input.substr(prefix.size());
    }
    return input;
}

std::string StripSuffix(const std::string &input, const std::string &suffix) {
    if (EndsWith(input, suffix)) {
        return input.substr(0, input.size() - suffix.size());
    }
    return input;
}

bool ConsumePrefix(std::string *input, const std::string &prefix) {
    if (!StartsWith(*input, prefix)) return false;
    *input = input->substr(prefix.size());
    return true;
}

bool ConsumeSuffix(std::string *input, const std::string &suffix) {
    if (!EndsWith(*input, suffix)) return false;
    *input = input->substr(0, input->size() - suffix.size());
    return true;
}

std::string StringTrim(const std::string &input) {
    if (input.empty()) return input;

    const char *first = input.data();
    const char *end   = first + input.size();
    const char *last  = end - 1;

    while (first < end) {
        if (isspace(*first)) {
            first++;
        } else {
            break;
        }
    }

    if (first == end) return std::string();

    while (last > first) {
        if (isspace(*last)) {
            last--;
        } else {
            break;
        }
    }

    return input.substr(first - input.data(), last - first + 1);
}

void StrTrim(std::string &input) {
    auto result = StringTrim(input);
    std::swap(input, result);
}

} // namespace sparrow
