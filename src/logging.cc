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
//

#include "sparrow/logging.h"

#include <atomic>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <mutex>

namespace sparrow {
namespace logging {

namespace {

const char* LevelName(int level) {
    switch (level) {
        case TRACE: return "TRACE";
        case DEBUG: return "DEBUG";
        case INFO:  return "INFO ";
        case WARN:  return "WARN ";
        case ERROR: return "ERROR";
        case FATAL: return "FATAL";
        default:    return "????";
    }
}

std::atomic<int> g_min_level{TRACE};
LogCallback g_callback = nullptr;
void* g_callback_userdata = nullptr;
std::mutex g_mutex;

std::string FormatTimestamp() {
    struct timespec ts;
#if defined(_WIN32)
    struct _timeb tb;
    _ftime_s(&tb);
    ts.tv_sec = static_cast<long>(tb.time);
    ts.tv_nsec = tb.millitm * 1000000;
#else
    clock_gettime(CLOCK_REALTIME, &ts);
#endif

    struct tm stm;
    time_t sec = static_cast<time_t>(ts.tv_sec);
#if defined(_WIN32)
    localtime_s(&stm, &sec);
#else
    localtime_r(&sec, &stm);
#endif

    char buff[32];
    int n = static_cast<int>(strftime(buff, sizeof(buff), "%Y-%m-%d %H:%M:%S", &stm));
    int ms = static_cast<int>(ts.tv_nsec / 1000000);
    n += snprintf(buff + n, sizeof(buff) - n, ".%03d", ms);
    return std::string(buff, n);
}

}  // namespace

void SetLevel(Level min_level) {
    g_min_level.store(min_level, std::memory_order_release);
}

Level GetLevel() {
    return static_cast<Level>(g_min_level.load(std::memory_order_acquire));
}

void SetCallback(LogCallback cb, void* userdata) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_callback = cb;
    g_callback_userdata = userdata;
}

void WriteLog(Level level, const char* file, int line, const std::string& message) {
    if (level < g_min_level.load(std::memory_order_acquire)) return;

    std::string line_str = FormatTimestamp() + " [" + LevelName(level) + "] " +
                           message + " (" + file + ":" + std::to_string(line) + ")\n";

    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_callback) {
        g_callback(level, line_str.c_str(), g_callback_userdata);
    } else {
        fputs(line_str.c_str(), stderr);
    }
}

}  // namespace logging
}  // namespace sparrow
