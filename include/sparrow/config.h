//
// Copyright 2025 The Sparrow Authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// ...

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
