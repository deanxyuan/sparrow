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

#ifndef SPARROW_DATE_H_
#define SPARROW_DATE_H_

#include <stdint.h>
#include <time.h>
#include <functional>
#include <string>

namespace sparrow {
namespace internal {
std::string __str_format_time(int64_t seconds, const char *format);

/**
 * @brief Get full time zone information
 * @param fn callback for output time zone information item by item
 * @return number of timezone count
 */
int __get_time_zone_info(
    std::function<void((const char *abbreviation, const char *utc, const char *timezone))> fn);
} // namespace internal

// format '2022-08-29 19:46:09'
inline std::string DateTimeString() { return internal::__str_format_time(time(NULL), "%F %T"); }

// format '20220829-19:46:09.000'
std::string FixTimestampString();

// format '2022-08-29T19:46:09.000+0800'
std::string UTCTimeString();

// format 'Mon Aug 29 19:35:54 2022'
inline std::string DateTimeFriendlyString() {
    return internal::__str_format_time(time(NULL), "%c");
}

// format '2022-08-29'
inline std::string DateString() { return internal::__str_format_time(time(NULL), "%F"); }

// format '08/29/22'
inline std::string ShortDateString() { return internal::__str_format_time(time(NULL), "%D"); }

// 	format '14:55:02'
inline std::string TimeString24Hour() { return internal::__str_format_time(time(NULL), "%X"); }

// format '02:55:02 pm'
inline std::string TimeString12Hour() { return internal::__str_format_time(time(NULL), "%r"); }

// Returns the current milliseconds time
int64_t GetCurrentMilliseconds();

// Returns the realtime nanoseconds time of the system
int64_t GetRealTimeNanoseconds();

// Returns the nanoseconds time of steady clock
int64_t GetMonotonicNanoseconds();

/**
 * @brief Init TimeZone Table
 * @param table must be map, multimap, unordered_map, unordered_multimap
 * @return number of timezone count
 */
template <typename TABLE>
inline int InitTimeZoneName(TABLE *table) {
    return internal::__get_time_zone_info(
        [table](const char *abbreviation, const char *utc, const char *timezone) {
            table->insert({abbreviation, timezone});
        });
}
template <typename TABLE>
inline int InitTimeZoneUTCOffset(TABLE *table) {
    return internal::__get_time_zone_info(
        [table](const char *abbreviation, const char *utc, const char *timezone) {
            table->insert({timezone, utc});
        });
}
} // namespace sparrow
#endif // SPARROW_DATE_H_
