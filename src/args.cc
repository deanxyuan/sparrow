//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#include "sparrow/args.h"

#include <cstdio>
#include <sstream>

namespace sp {

Args::Args(const std::string& description)
    : description_(description), help_flag_(false) {}

Args::~Args() {
    for (auto& opt : options_) {
        switch (opt.type) {
            case Option::kInt:    delete opt.data.int_val;    break;
            case Option::kDouble: delete opt.data.double_val; break;
            case Option::kString: delete opt.data.str_val;   break;
            case Option::kFlag:   delete opt.data.bool_val;  break;
        }
    }
}

int& Args::Int(const std::string& name, int default_val, const std::string& help) {
    Option opt;
    opt.name = name;
    opt.type = Option::kInt;
    opt.help = help;
    int* p = new int(default_val);
    opt.data.int_val = p;
    options_.push_back(opt);
    return *p;
}

double& Args::Double(const std::string& name, double default_val, const std::string& help) {
    Option opt;
    opt.name = name;
    opt.type = Option::kDouble;
    opt.help = help;
    double* p = new double(default_val);
    opt.data.double_val = p;
    options_.push_back(opt);
    return *p;
}

std::string& Args::String(const std::string& name, const std::string& default_val,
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

bool& Args::Flag(const std::string& name, const std::string& help) {
    Option opt;
    opt.name = name;
    opt.type = Option::kFlag;
    opt.help = help;
    bool* p = new bool(false);
    opt.data.bool_val = p;
    options_.push_back(opt);
    return *p;
}

bool Args::Parse(int argc, char* argv[]) {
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
                        case Option::kFlag:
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
                        case Option::kFlag:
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

std::string Args::Help() const {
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

void Args::PrintHelp() const { fputs(Help().c_str(), stderr); }

}  // namespace sp
