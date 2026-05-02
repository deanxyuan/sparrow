//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#include "sparrow/path.h"

#include <string>
#include <vector>

namespace sparrow {
namespace path {

std::string Dirname(const std::string& path) {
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

std::string Basename(const std::string& path, bool strip_extension) {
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

std::string Normalize(const std::string& path) {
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
