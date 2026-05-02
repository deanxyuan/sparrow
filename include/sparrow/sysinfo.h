//
// Copyright 2022 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#ifndef SPARROW_SYSINFO_H_
#define SPARROW_SYSINFO_H_
#include <stdint.h>

#include <string>

namespace sparrow {
// returns the current working directory
std::string GetWorkDirectory();

// returns the current process id
uint32_t GetPID();

// returns the current thread id
uint32_t GetTID();

uint32_t GetCachedTID();

std::string GetEnv(const std::string &name);
bool SetEnv(const std::string &name, const std::string &value, bool overwrite);
bool DeleteEnv(const std::string &name);

void SleepForMicroseconds(int micros);

// Return error description, error code from errno or getlasterror
std::string ErrorDescription(const std::string &prefix = std::string());
} // namespace sparrow

// get evn

#endif // SPARROW_SYSINFO_H_
