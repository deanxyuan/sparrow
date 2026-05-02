//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#ifndef SPARROW_ARGS_H_
#define SPARROW_ARGS_H_

#include <functional>
#include <string>
#include <vector>

namespace sparrow {

class Args {
public:
    explicit Args(const std::string& description = "");
    ~Args();

    Args(const Args&) = delete;
    Args& operator=(const Args&) = delete;

    // Define a named option with type deduction and default value.
    // Supported types: int, double, std::string, bool (flag).
    // Usage:
    //   Args args("My program");
    //   int& port = args.Int("--port", 8080, "listen port");
    //   std::string& host = args.String("--host", "0.0.0.0", "bind address");
    //   bool& verbose = args.Flag("--verbose", "enable verbose output");
    //   args.Parse(argc, argv);

    int& Int(const std::string& name, int default_val, const std::string& help);
    double& Double(const std::string& name, double default_val, const std::string& help);
    std::string& String(const std::string& name, const std::string& default_val,
                         const std::string& help);
    bool& Flag(const std::string& name, const std::string& help);
    bool Parse(int argc, char* argv[]);
    const std::vector<std::string>& Rest() const { return rest_; }
    const std::string& Program() const { return program_; }
    std::string Help() const;
    void PrintHelp() const;

private:
    struct Option {
        std::string name;
        enum Type { kInt, kDouble, kString, kFlag } type;
        std::string help;
        union {
            int* int_val;
            double* double_val;
            std::string* str_val;
            bool* bool_val;
        } data;
    };

    std::string description_;
    std::string program_;
    std::vector<Option> options_;
    std::vector<std::string> rest_;
    bool help_flag_;
};

}  // namespace sparrow

#endif  // SPARROW_ARGS_H_
