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

#include <time.h>

namespace sparrow {
namespace internal {
std::string __str_format_time(const char *format) {
    time_t timer = time(NULL);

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
} // namespace sparrow
