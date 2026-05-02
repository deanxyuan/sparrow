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

#ifndef SPARROW_URL_H_
#define SPARROW_URL_H_

#include <cstdlib>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace sparrow {

class URL {
public:
    static URL Parse(const std::string& url_str);

    const std::string& Scheme() const { return scheme_; }
    const std::string& Host() const { return host_; }
    int Port() const { return port_; }
    const std::string& Path() const { return path_; }
    const std::string& Query() const { return query_; }
    const std::string& Fragment() const { return fragment_; }

    std::map<std::string, std::string> QueryParams() const;
    std::string ToString() const;

private:
    std::string scheme_;
    std::string host_;
    int port_ = 0;
    std::string path_;
    std::string query_;
    std::string fragment_;
};

inline URL URL::Parse(const std::string& url_str) {
    URL url;
    const char* p = url_str.c_str();

    // Scheme
    const char* s = p;
    while (*s && *s != ':' && *s != '/') ++s;
    if (*s == ':' && s[1] != '\0' && s[2] != '\0' && s[1] == '/' && s[2] == '/') {
        url.scheme_ = std::string(p, s - p);
        s += 3;  // skip "://"
    } else {
        s = p;  // no scheme, start from beginning
    }

    // Host (and port)
    const char* host_start = s;
    while (*s && *s != ':' && *s != '/' && *s != '?' && *s != '#') ++s;
    url.host_ = std::string(host_start, s - host_start);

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
        url.path_ = std::string(path_start, s - path_start);
    }

    // Query
    if (*s == '?') {
        ++s;
        const char* q_start = s;
        while (*s && *s != '#') ++s;
        url.query_ = std::string(q_start, s - q_start);
    }

    // Fragment
    if (*s == '#') {
        ++s;
        url.fragment_ = std::string(s);
    }

    return url;
}

inline std::map<std::string, std::string> URL::QueryParams() const {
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

inline std::string URL::ToString() const {
    std::stringstream ss;
    if (!scheme_.empty()) ss << scheme_ << "://";
    ss << host_;
    if (port_ > 0) ss << ":" << port_;
    if (!path_.empty()) ss << path_;
    if (!query_.empty()) ss << "?" << query_;
    if (!fragment_.empty()) ss << "#" << fragment_;
    return ss.str();
}

inline std::string UrlEncode(const std::string& input) {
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

inline std::string UrlDecode(const std::string& input) {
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

}  // namespace sparrow

#endif  // SPARROW_URL_H_
