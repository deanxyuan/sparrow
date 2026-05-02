//
// Copyright 2025 The Sparrow Authors.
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

#ifndef SPARROW_STR_H_
#define SPARROW_STR_H_

#include <sstream>
#include <string>
#include <vector>

namespace sparrow {

// ---- Concatenation ----

namespace internal {
inline void StrCatAppend(std::stringstream&) {}

template <typename T, typename... Args>
inline void StrCatAppend(std::stringstream& ss, const T& first, const Args&... rest) {
    ss << first;
    StrCatAppend(ss, rest...);
}
}  // namespace internal

template <typename... Args>
inline std::string StrCat(const Args&... args) {
    std::stringstream ss;
    internal::StrCatAppend(ss, args...);
    return ss.str();
}

// ---- Join ----

template <typename Container>
inline std::string StrJoin(const Container& items, const std::string& separator) {
    std::stringstream ss;
    bool first = true;
    for (const auto& item : items) {
        if (!first) ss << separator;
        ss << item;
        first = false;
    }
    return ss.str();
}

// ---- Replace ----

inline std::string StrReplace(const std::string& input, const std::string& from,
                               const std::string& to) {
    if (from.empty()) return input;
    std::string result;
    result.reserve(input.size());
    size_t pos = 0;
    size_t found = input.find(from, pos);
    while (found != std::string::npos) {
        result.append(input, pos, found - pos);
        result.append(to);
        pos = found + from.size();
        found = input.find(from, pos);
    }
    result.append(input, pos);
    return result;
}

// ---- Contains ----

inline bool Contains(const std::string& haystack, const std::string& needle) {
    return haystack.find(needle) != std::string::npos;
}

inline bool Contains(const std::string& haystack, char needle) {
    return haystack.find(needle) != std::string::npos;
}

// ---- SplitInto ----

inline bool SplitInto(const std::string& input, char delimiter, std::string* left,
                       std::string* right) {
    size_t pos = input.find(delimiter);
    if (pos == std::string::npos) return false;
    if (left) *left = input.substr(0, pos);
    if (right) *right = input.substr(pos + 1);
    return true;
}

// ---- ToNumber / ToString ----

template <typename T>
inline bool ToNumber(const std::string& str, T* value) {
    if (str.empty()) return false;
    std::stringstream ss(str);
    T v;
    ss >> v;
    if (ss.fail() || !ss.eof()) return false;
    *value = v;
    return true;
}

template <typename T>
inline std::string ToString(const T& value) {
    std::stringstream ss;
    ss << value;
    return ss.str();
}

// Optimized overloads for numeric types
template <>
inline std::string ToString<int>(const int& v) { return std::to_string(v); }
template <>
inline std::string ToString<long>(const long& v) { return std::to_string(v); }
template <>
inline std::string ToString<long long>(const long long& v) { return std::to_string(v); }
template <>
inline std::string ToString<unsigned int>(const unsigned int& v) { return std::to_string(v); }
template <>
inline std::string ToString<unsigned long>(const unsigned long& v) { return std::to_string(v); }
template <>
inline std::string ToString<unsigned long long>(const unsigned long long& v) {
    return std::to_string(v);
}
template <>
inline std::string ToString<float>(const float& v) { return std::to_string(v); }
template <>
inline std::string ToString<double>(const double& v) { return std::to_string(v); }
template <>
inline std::string ToString<long double>(const long double& v) { return std::to_string(v); }

}  // namespace sparrow

#endif  // SPARROW_STR_H_
