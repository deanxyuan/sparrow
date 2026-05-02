//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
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

std::string Dirname(const std::string& path);
std::string Basename(const std::string& path, bool strip_extension = false);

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

std::string Normalize(const std::string& path);

}  // namespace path
}  // namespace sparrow

#endif  // SPARROW_PATH_H_
