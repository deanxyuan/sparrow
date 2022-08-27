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

#ifndef SPARROW_STRINGS_STR_SPLIT_H_
#define SPARROW_STRINGS_STR_SPLIT_H_

#include <string>
#include <vector>
#include <functional>

namespace sparrow {
int StrSplit(const std::string &input, const std::string &delimiters,
             std::vector<std::string> *result);
std::vector<std::string> StrSplit(const std::string &input, const std::string &delimiters);

int StrSplit(const std::string &input, std::function<bool(char)> predicate,
             std::vector<std::string> *result);

std::vector<std::string> StrSplit(const std::string &input, std::function<bool(char)> predicate);

} // namespace sparrow
#endif // SPARROW_STRINGS_STR_SPLIT_H_
