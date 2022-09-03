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

#include <inttypes.h>

namespace sparrow {
namespace internal {
std::string __str_format_time(int64_t seconds, const char *format) {
    time_t timer = static_cast<time_t>(seconds);

    struct tm stm;

#if defined(_WIN32)
    localtime_s(&stm, &timer);
#else
    localtime_r(&timer, &stm);
#endif

    // "%F %T" 2020-05-10 01:43:06
    char buff[64] = {0};

    int len = strftime(buff, sizeof(buff), format, &stm);

    return std::string(buff, len);
}
} // namespace internal
std::string FixTimestampString() {
    int64_t current = GetCurrentMilliseconds();
    std::string res = internal::__str_format_time(current / 1000, "%Y%m%d-%H:%M:%S.");

    char buff[12];
    int len = snprintf(buff, sizeof(buff), "%03" PRId64, current % 1000);
    return res + std::string(buff, len);
}
std::string UTCTimeString() {
    int64_t current = GetCurrentMilliseconds();
    std::string res = internal::__str_format_time(current / 1000, "%FT%T.000%z");

    char buff[12];
    snprintf(buff, sizeof(buff), "%03" PRId64, current % 1000);

    res[20] = buff[0];
    res[21] = buff[1];
    res[22] = buff[2];
    return res;
}
} // namespace sparrow
