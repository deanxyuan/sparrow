//
// Copyright 2022 The Sparrow Authors.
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
#include "sparrow/date.h"
#include "src/os/platform.h"

#include <chrono>

namespace sparrow {

#ifdef _WIN32
static LARGE_INTEGER g_start_time;
static double g_time_scale = []() -> double {
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&g_start_time);
    return 1.0 / (double)frequency.QuadPart;
}();
#endif // _WIN32

constexpr int64_t kNanosPerSecond = 1000 * 1000 * 1000;
constexpr int64_t kMicroPerSecond = 1000 * 1000;
constexpr int64_t kMilliPerSecond = 1000;

#if defined(__GNUC__)
int64_t GetCurrentMilliseconds() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (int64_t)tv.tv_sec * kMilliPerSecond + tv.tv_usec / 1000;
}

int64_t GetRealTimeNanoseconds() {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return ts.tv_sec * kNanosPerSecond + ts.tv_nsec;
}

int64_t GetMonotonicNanoseconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * kNanosPerSecond + ts.tv_nsec;
}

#elif defined(_WIN32)
int64_t GetCurrentMilliseconds() {
    struct _timeb tb;
    _ftime_s(&tb);
    return (int64_t)tb.time * kMilliPerSecond + tb.millitm;
}

int64_t GetRealTimeNanoseconds() {
    struct _timeb tb;
    _ftime_s(&tb);
    int64_t tv_sec  = (int64_t)tb.time;
    int32_t tv_nsec = tb.millitm * 1000000;
    return tv_sec * kNanosPerSecond + tv_nsec;
}

int64_t GetMonotonicNanoseconds() {
    LARGE_INTEGER performance_count;
    QueryPerformanceCounter(&performance_count);
    LONGLONG diff   = performance_count.QuadPart - g_start_time.QuadPart;
    double value    = (double)diff * g_time_scale;
    int64_t tv_sec  = (int64_t)value;
    int32_t tv_nsec = (int32_t)((value - (double)tv_sec) * 1e9);
    return tv_sec * kNanosPerSecond + tv_nsec;
}
#else
int64_t GetCurrentMilliseconds() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::system_clock::now().time_since_epoch())
        .count();
}

int64_t GetRealTimeNanoseconds() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
               std::chrono::system_clock::now().time_since_epoch())
        .count();
}

int64_t GetMonotonicNanoseconds() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
}
#endif
} // namespace sparrow
