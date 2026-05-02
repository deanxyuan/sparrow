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

#ifndef SPARROW_PATH_H_
#define SPARROW_PATH_H_

#include <string>
#include <vector>

namespace sparrow {
namespace path {

#ifdef _WIN32
constexpr char kSep = '\\';
inline bool IsSep(char c) { return c == '\\' || c == '/'; }
#else
constexpr char kSep = '/';
inline bool IsSep(char c) { return c == '/'; }
#endif

inline std::string Join(const std::string& a, const std::string& b) {
    if (a.empty()) return b;
    if (b.empty()) return a;
    if (IsSep(b[0])) return b;
    if (IsSep(a.back())) return a + b;
    return a + kSep + b;
}

inline std::string Dirname(const std::string& path) {
    if (path.empty()) return ".";
    size_t end = path.size() - 1;
    while (end > 0 && IsSep(path[end])) --end;
    size_t pos = path.rfind(kSep, end);
#ifdef _WIN32
    if (pos == std::string::npos)
        pos = path.rfind((kSep == '\\') ? '/' : '\\', end);
#endif
    if (pos == std::string::npos) return ".";
    if (pos == 0) return std::string(1, path[0]);
    size_t dir_end = pos;
    while (dir_end > 0 && IsSep(path[dir_end - 1])) --dir_end;
    if (dir_end == 0) return std::string(1, path[0]);
    return path.substr(0, dir_end);
}

inline std::string Basename(const std::string& path, bool strip_extension = false) {
    if (path.empty()) return "";
    size_t end = path.size() - 1;
    while (end > 0 && IsSep(path[end])) --end;
    size_t pos = path.rfind(kSep, end);
#ifdef _WIN32
    if (pos == std::string::npos)
        pos = path.rfind((kSep == '\\') ? '/' : '\\', end);
#endif
    std::string name = (pos == std::string::npos) ? path.substr(0, end + 1)
                                                   : path.substr(pos + 1, end - pos);
    if (strip_extension) {
        size_t dot = name.rfind('.');
        if (dot != std::string::npos && dot > 0) name = name.substr(0, dot);
    }
    return name;
}

inline std::string Extension(const std::string& path) {
    std::string name = Basename(path, false);
    size_t dot = name.rfind('.');
    if (dot == std::string::npos || dot == 0) return "";
    return name.substr(dot);
}

inline bool IsAbsolute(const std::string& path) {
    if (path.empty()) return false;
#ifdef _WIN32
    if (path.size() >= 2 && path[1] == ':' && IsSep(path[0])) return true;
#endif
    return IsSep(path[0]);
}

inline bool IsRoot(const std::string& path) {
#ifdef _WIN32
    if (path.size() == 3 && path[1] == ':' && IsSep(path[0]) && IsSep(path[2])) return true;
#endif
    return path.size() == 1 && IsSep(path[0]);
}

inline std::string Normalize(const std::string& path) {
    if (path.empty()) return ".";

    bool is_abs = IsAbsolute(path);
    std::vector<std::string> parts;
    std::string current;

    for (size_t i = 0; i < path.size(); ++i) {
        if (IsSep(path[i])) {
            if (current == "..") {
                if (!parts.empty() && parts.back() != "..")
                    parts.pop_back();
                else if (!is_abs)
                    parts.push_back("..");
            } else if (!current.empty() && current != ".") {
                parts.push_back(current);
            }
            current.clear();
        } else {
            current += path[i];
        }
    }

    if (current == "..") {
        if (!parts.empty() && parts.back() != "..")
            parts.pop_back();
        else if (!is_abs)
            parts.push_back("..");
    } else if (!current.empty() && current != ".") {
        parts.push_back(current);
    }

    if (parts.empty()) return is_abs ? std::string(1, kSep) : ".";

    std::string result;
    if (is_abs) result += kSep;
    result += parts[0];
    for (size_t i = 1; i < parts.size(); ++i) {
        result += kSep;
        result += parts[i];
    }
    return result;
}

}  // namespace path
}  // namespace sparrow

#endif  // SPARROW_PATH_H_
