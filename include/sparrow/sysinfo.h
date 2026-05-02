//
// Copyright 2022 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#ifndef SPARROW_SYSINFO_H_
#define SPARROW_SYSINFO_H_

#include <cstdint>
#include <string>

namespace sp {

// Current working directory.
std::string GetWorkDirectory();

// Directory containing the current executable.
std::string GetProcessDirectory();

// Current user's home directory.
std::string GetHomeDirectory();

// Current process ID.
uint32_t GetPID();

// Current thread ID (system-wide, cached after first call).
uint32_t GetTID();

// Cached thread ID -- avoids syscall on repeated access.
uint32_t GetCachedTID();

// Number of logical CPU cores.
int GetCPUCount();

// System hostname.
std::string GetHostname();

// Environment variables.
std::string GetEnv(const std::string& name);
bool SetEnv(const std::string& name, const std::string& value, bool overwrite);
bool DeleteEnv(const std::string& name);

// Sleep for the given number of microseconds.
void SleepForMicroseconds(int micros);

// Last system error description (errno on POSIX, GetLastError on Windows).
std::string ErrorDescription(const std::string& prefix = std::string());

}  // namespace sp

#endif  // SPARROW_SYSINFO_H_
