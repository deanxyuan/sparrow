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

#ifndef SPARROW_DATE_DT_FORMAT_H_
#define SPARROW_DATE_DT_FORMAT_H_

#include <string>

namespace sparrow {
namespace internal {
std::string __str_format_time(const char *format);
} // namespace internal

// format '2022-08-29 19:46:09'
inline std::string DateTimeString() { return internal::__str_format_time("%F %T"); }

// format '20220829-19:46:09.000'
inline std::string FixTimeStampString() {
    return internal::__str_format_time("%Y%m%d-%H:%M:%S.000");
}

// format '2022-08-29T19:46:09.000+0800'
inline std::string UTCTimeString() { return internal::__str_format_time("%FT%T.000%z"); }

// format 'Mon Aug 29 19:35:54 2022'
inline std::string DateTimeFriendlyString() { return internal::__str_format_time("%c"); }

// format '2022-08-29'
inline std::string ShortDateString() { return internal::__str_format_time("%F"); }

// format '08/29/22'
inline std::string ShortDateString2() { return internal::__str_format_time("%D"); }

// 	format '14:55:02'
inline std::string ShortTimeString() { return internal::__str_format_time("%X"); }

// format '02:55:02 pm'
inline std::string ShortTimeString2() { return internal::__str_format_time("%r"); }

} // namespace sparrow
#endif // SPARROW_DATE_DT_FORMAT_H_
