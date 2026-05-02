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

#include "sparrow/config.h"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace sparrow {

static std::string TrimLine(const std::string& line) {
    size_t start = 0;
    while (start < line.size() && (line[start] == ' ' || line[start] == '\t')) ++start;
    size_t end = line.size();
    while (end > start && (line[end - 1] == ' ' || line[end - 1] == '\t' || line[end - 1] == '\r'))
        --end;
    return line.substr(start, end - start);
}

static std::string StripComment(const std::string& line) {
    bool in_quote = false;
    for (size_t i = 0; i < line.size(); ++i) {
        if (line[i] == '"' || line[i] == '\'') in_quote = !in_quote;
        if (!in_quote && (line[i] == ';' || line[i] == '#')) return line.substr(0, i);
    }
    return line;
}

bool Config::LoadFile(const std::string& path, std::string* error) {
    std::ifstream file(path.c_str());
    if (!file.is_open()) {
        if (error) *error = "cannot open file: " + path;
        return false;
    }
    std::stringstream ss;
    ss << file.rdbuf();
    return ParseString(ss.str(), error);
}

bool Config::ParseString(const std::string& content, std::string* error) {
    data_.clear();
    std::string current_section;
    std::istringstream stream(content);
    std::string raw_line;
    int line_no = 0;

    while (std::getline(stream, raw_line)) {
        ++line_no;
        std::string line = StripComment(raw_line);
        line = TrimLine(line);
        if (line.empty()) continue;

        if (line[0] == '[') {
            size_t end = line.find(']');
            if (end == std::string::npos) {
                if (error) {
                    std::ostringstream oss;
                    oss << "line " << line_no << ": missing closing ']'";
                    *error = oss.str();
                }
                data_.clear();
                return false;
            }
            current_section = TrimLine(line.substr(1, end - 1));
        } else {
            size_t eq = line.find('=');
            if (eq == std::string::npos) {
                if (error) {
                    std::ostringstream oss;
                    oss << "line " << line_no << ": expected 'key=value'";
                    *error = oss.str();
                }
                data_.clear();
                return false;
            }
            std::string key = TrimLine(line.substr(0, eq));
            std::string val = TrimLine(line.substr(eq + 1));
            if (key.empty()) {
                if (error) {
                    std::ostringstream oss;
                    oss << "line " << line_no << ": empty key";
                    *error = oss.str();
                }
                data_.clear();
                return false;
            }
            data_[current_section][key] = val;
        }
    }
    return true;
}

std::string Config::GetString(const std::string& section, const std::string& key,
                               const std::string& default_val) const {
    auto si = data_.find(section);
    if (si == data_.end()) return default_val;
    auto ki = si->second.find(key);
    if (ki == si->second.end()) return default_val;
    return ki->second;
}

int Config::GetInt(const std::string& section, const std::string& key, int default_val) const {
    std::string s = GetString(section, key, "");
    if (s.empty()) return default_val;
    char* end = nullptr;
    long v = std::strtol(s.c_str(), &end, 10);
    if (end == s.c_str() || *end != '\0') return default_val;
    return static_cast<int>(v);
}

double Config::GetDouble(const std::string& section, const std::string& key,
                          double default_val) const {
    std::string s = GetString(section, key, "");
    if (s.empty()) return default_val;
    char* end = nullptr;
    double v = std::strtod(s.c_str(), &end);
    if (end == s.c_str() || *end != '\0') return default_val;
    return v;
}

bool Config::GetBool(const std::string& section, const std::string& key, bool default_val) const {
    std::string s = GetString(section, key, "");
    if (s.empty()) return default_val;
    std::string lower = s;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    if (lower == "true" || lower == "yes" || lower == "1" || lower == "on") return true;
    if (lower == "false" || lower == "no" || lower == "0" || lower == "off") return false;
    return default_val;
}

bool Config::HasSection(const std::string& section) const {
    return data_.find(section) != data_.end();
}

bool Config::HasKey(const std::string& section, const std::string& key) const {
    auto si = data_.find(section);
    if (si == data_.end()) return false;
    return si->second.find(key) != si->second.end();
}

std::vector<std::string> Config::Sections() const {
    std::vector<std::string> result;
    for (const auto& pair : data_) result.push_back(pair.first);
    return result;
}

std::vector<std::string> Config::Keys(const std::string& section) const {
    std::vector<std::string> result;
    auto si = data_.find(section);
    if (si != data_.end()) {
        for (const auto& pair : si->second) result.push_back(pair.first);
    }
    return result;
}

}  // namespace sparrow
