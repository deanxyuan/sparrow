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

#ifndef SPARROW_ARGS_H_
#define SPARROW_ARGS_H_

#include <cstdio>
#include <functional>
#include <sstream>
#include <string>
#include <vector>

namespace sparrow {

class Args {
public:
    Args(const std::string& description = "")
        : description_(description), help_flag_(false) {}

    ~Args() {
        for (auto& opt : options_) {
            switch (opt.type) {
                case Option::kInt:    delete opt.data.int_val;    break;
                case Option::kDouble: delete opt.data.double_val; break;
                case Option::kString: delete opt.data.str_val;   break;
                case Option::kFlag:   delete opt.data.bool_val;  break;
            }
        }
    }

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

    // Parse command line. Returns false if --help was requested or parsing fails.
    bool Parse(int argc, char* argv[]);

    // Positional arguments remaining after named options are consumed.
    const std::vector<std::string>& Rest() const { return rest_; }

    // Program name (argv[0]).
    const std::string& Program() const { return program_; }

    // Generate help text.
    std::string Help() const;

    // Print help to stderr and exit (convenience for Parse failure).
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

inline int& Args::Int(const std::string& name, int default_val, const std::string& help) {
    Option opt;
    opt.name = name;
    opt.type = Option::kInt;
    opt.help = help;
    int* p = new int(default_val);
    opt.data.int_val = p;
    options_.push_back(opt);
    return *p;
}

inline double& Args::Double(const std::string& name, double default_val, const std::string& help) {
    Option opt;
    opt.name = name;
    opt.type = Option::kDouble;
    opt.help = help;
    double* p = new double(default_val);
    opt.data.double_val = p;
    options_.push_back(opt);
    return *p;
}

inline std::string& Args::String(const std::string& name, const std::string& default_val,
                                   const std::string& help) {
    Option opt;
    opt.name = name;
    opt.type = Option::kString;
    opt.help = help;
    std::string* p = new std::string(default_val);
    opt.data.str_val = p;
    options_.push_back(opt);
    return *p;
}

inline bool& Args::Flag(const std::string& name, const std::string& help) {
    Option opt;
    opt.name = name;
    opt.type = Option::kFlag;
    opt.help = help;
    bool* p = new bool(false);
    opt.data.bool_val = p;
    options_.push_back(opt);
    return *p;
}

inline bool Args::Parse(int argc, char* argv[]) {
    program_ = argv[0];

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--help" || arg == "-h") {
            help_flag_ = true;
            return false;
        }

        bool matched = false;
        for (auto& opt : options_) {
            if (opt.type == Option::kFlag) {
                if (arg == opt.name) {
                    *opt.data.bool_val = true;
                    matched = true;
                    break;
                }
            } else {
                std::string prefix = opt.name + "=";
                if (arg.compare(0, prefix.size(), prefix) == 0) {
                    std::string val = arg.substr(prefix.size());
                    switch (opt.type) {
                        case Option::kInt:
                            *opt.data.int_val = std::stoi(val);
                            break;
                        case Option::kDouble:
                            *opt.data.double_val = std::stod(val);
                            break;
                        case Option::kString:
                            *opt.data.str_val = val;
                            break;
                        default:
                            break;
                    }
                    matched = true;
                    break;
                }
                // --name value (space-separated)
                if (arg == opt.name && i + 1 < argc) {
                    ++i;
                    std::string val = argv[i];
                    switch (opt.type) {
                        case Option::kInt:
                            *opt.data.int_val = std::stoi(val);
                            break;
                        case Option::kDouble:
                            *opt.data.double_val = std::stod(val);
                            break;
                        case Option::kString:
                            *opt.data.str_val = val;
                            break;
                        default:
                            break;
                    }
                    matched = true;
                    break;
                }
            }
        }
        if (!matched) rest_.push_back(arg);
    }
    return true;
}

inline std::string Args::Help() const {
    std::ostringstream ss;
    if (!description_.empty()) ss << description_ << "\n\n";
    ss << "Usage: " << program_ << " [options]\n\nOptions:\n";
    ss << "  -h, --help         Show this help\n";
    for (const auto& opt : options_) {
        ss << "  " << opt.name;
        switch (opt.type) {
            case Option::kInt:
                ss << "=<int>";
                break;
            case Option::kDouble:
                ss << "=<double>";
                break;
            case Option::kString:
                ss << "=<string>";
                break;
            case Option::kFlag:
                break;
        }
        if (!opt.help.empty()) ss << "    " << opt.help;
        ss << "\n";
    }
    return ss.str();
}

inline void Args::PrintHelp() const { fputs(Help().c_str(), stderr); }

}  // namespace sparrow

#endif  // SPARROW_ARGS_H_
