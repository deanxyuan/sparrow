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

#ifndef SPARROW_CONFIG_H_
#define SPARROW_CONFIG_H_

#include <map>
#include <string>
#include <vector>

namespace sparrow {

class Config {
public:
    Config() = default;

    bool LoadFile(const std::string& path, std::string* error = nullptr);
    bool ParseString(const std::string& content, std::string* error = nullptr);

    std::string GetString(const std::string& section, const std::string& key,
                          const std::string& default_val = "") const;
    int GetInt(const std::string& section, const std::string& key, int default_val = 0) const;
    double GetDouble(const std::string& section, const std::string& key,
                     double default_val = 0.0) const;
    bool GetBool(const std::string& section, const std::string& key,
                 bool default_val = false) const;

    bool HasSection(const std::string& section) const;
    bool HasKey(const std::string& section, const std::string& key) const;

    // Returns all section names
    std::vector<std::string> Sections() const;

    // Returns all keys in a section
    std::vector<std::string> Keys(const std::string& section) const;

private:
    // map<section, map<key, value>>
    std::map<std::string, std::map<std::string, std::string>> data_;
};

}  // namespace sparrow

#endif  // SPARROW_CONFIG_H_
