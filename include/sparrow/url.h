//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#ifndef SPARROW_URL_H_
#define SPARROW_URL_H_

#include <map>
#include <string>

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

std::string UrlEncode(const std::string& input);
std::string UrlDecode(const std::string& input);

}  // namespace sparrow

#endif  // SPARROW_URL_H_
