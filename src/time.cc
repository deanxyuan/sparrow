//
// Copyright 2022 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#include "sparrow/c/time.h"

#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <Windows.h>
#include <processthreadsapi.h>
#include <sys/types.h>
#include <sys/timeb.h>
#else
#include <unistd.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <fcntl.h>
#include <errno.h>
#endif

extern "C" {

#ifdef _WIN32
static LARGE_INTEGER g_start_time;
static double g_time_scale;

void sp_time_init() {
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&g_start_time);
    g_time_scale = 1.0 / (double)frequency.QuadPart;
}

void sp_system_clock(struct sp_time_sepc_t *ts) {
    struct _timeb tb;
    _ftime_s(&tb);
    ts->tv_sec = (int64_t)tb.time;
    ts->tv_nsec = tb.millitm * 1000 * 1000;
}
void sp_steady_clock(struct sp_time_sepc_t *ts) {
    static bool initialized = false;
    if (!initialized) {
        sp_time_init();
        initialized = true;
    }
    LARGE_INTEGER performance_count;
    QueryPerformanceCounter(&performance_count);
    LONGLONG diff = performance_count.QuadPart - g_start_time.QuadPart;
    double value = (double)diff * g_time_scale;
    ts->tv_sec = (int64_t)value;
    ts->tv_nsec = (int32_t)((value - (double)ts->tv_sec) * 1e9);
}
#else
void sp_time_init() {}
void sp_system_clock(struct sp_time_sepc_t *ts) {
    struct timespec temp;
    clock_gettime(CLOCK_REALTIME, &temp);
    ts->tv_sec = temp.tv_sec;
    ts->tv_nsec = temp.tv_nsec;
}
void sp_steady_clock(struct sp_time_sepc_t *ts) {
    struct timespec temp;
    clock_gettime(CLOCK_MONOTONIC, &temp);
    ts->tv_sec = temp.tv_sec;
    ts->tv_nsec = temp.tv_nsec;
}
#endif // _WIN32

int sp_format_time(const char *fmt, char out[32]) {
    time_t timer = time(NULL);

    struct tm stm;

#if defined(_WIN32)
    localtime_s(&stm, &timer);
#else
    localtime_r(&timer, &stm);
#endif

    // "%F %T" 2020-05-10 01:43:06
    char buff[64] = {0};

    int n = static_cast<int>(strftime(buff, sizeof(buff), fmt, &stm));
    if (n > 0 && n < 32) {
        memcpy(out, buff, static_cast<size_t>(n + 1));
    }
    return n;
}

void sp_sleep(int ms) {
#ifdef _WIN32
    Sleep(static_cast<DWORD>(ms));
#else
    usleep(ms * 1000);
#endif
}

} // extern "C"
