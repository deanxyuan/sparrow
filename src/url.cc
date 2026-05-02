//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#include "sparrow/url.h"

#include <cstdlib>
#include <sstream>

namespace sp {

URL URL::Parse(const std::string& url_str) {
    URL url;
    const char* p = url_str.c_str();

    // Scheme
    const char* s = p;
    while (*s && *s != ':' && *s != '/') ++s;
    if (*s == ':' && s[1] != '\0' && s[2] != '\0' && s[1] == '/' && s[2] == '/') {
        url.scheme_ = std::string(p, static_cast<size_t>(s - p));
        s += 3;  // skip "://"
    } else {
        s = p;  // no scheme, start from beginning
    }

    // Host (and port)
    const char* host_start = s;
    while (*s && *s != ':' && *s != '/' && *s != '?' && *s != '#') ++s;
    url.host_ = std::string(host_start, static_cast<size_t>(s - host_start));

    // Port
    if (*s == ':') {
        ++s;
        int port = 0;
        while (*s >= '0' && *s <= '9') {
            port = port * 10 + (*s - '0');
            ++s;
        }
        url.port_ = port;
    }

    // Path
    if (*s == '/') {
        const char* path_start = s;
        while (*s && *s != '?' && *s != '#') ++s;
        url.path_ = std::string(path_start, static_cast<size_t>(s - path_start));
    }

    // Query
    if (*s == '?') {
        ++s;
        const char* q_start = s;
        while (*s && *s != '#') ++s;
        url.query_ = std::string(q_start, static_cast<size_t>(s - q_start));
    }

    // Fragment
    if (*s == '#') {
        ++s;
        url.fragment_ = std::string(s);
    }

    return url;
}

std::map<std::string, std::string> URL::QueryParams() const {
    std::map<std::string, std::string> params;
    if (query_.empty()) return params;

    std::stringstream ss(query_);
    std::string pair;
    while (std::getline(ss, pair, '&')) {
        size_t eq = pair.find('=');
        if (eq != std::string::npos) {
            params[pair.substr(0, eq)] = pair.substr(eq + 1);
        } else {
            params[pair] = "";
        }
    }
    return params;
}

std::string URL::ToString() const {
    std::stringstream ss;
    if (!scheme_.empty()) ss << scheme_ << "://";
    ss << host_;
    if (port_ > 0) ss << ":" << port_;
    if (!path_.empty()) ss << path_;
    if (!query_.empty()) ss << "?" << query_;
    if (!fragment_.empty()) ss << "#" << fragment_;
    return ss.str();
}

std::string UrlEncode(const std::string& input) {
    static const char kHex[] = "0123456789ABCDEF";
    std::string result;
    result.reserve(input.size() * 3);
    for (char c : input) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~') {
            result += c;
        } else if (c == ' ') {
            result += '+';
        } else {
            result += '%';
            result += kHex[(unsigned char)c >> 4];
            result += kHex[(unsigned char)c & 0x0f];
        }
    }
    return result;
}

std::string UrlDecode(const std::string& input) {
    std::string result;
    result.reserve(input.size());
    for (size_t i = 0; i < input.size(); ++i) {
        if (input[i] == '%' && i + 2 < input.size()) {
            char hex[3] = {input[i + 1], input[i + 2], '\0'};
            result += static_cast<char>(std::strtol(hex, nullptr, 16));
            i += 2;
        } else if (input[i] == '+') {
            result += ' ';
        } else {
            result += input[i];
        }
    }
    return result;
}

}  // namespace sp
