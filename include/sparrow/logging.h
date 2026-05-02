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

#ifndef SPARROW_LOGGING_H_
#define SPARROW_LOGGING_H_

#include <sstream>
#include <string>

namespace sparrow {
namespace logging {

enum Level { TRACE = 0, DEBUG = 1, INFO = 2, WARN = 3, ERROR = 4, FATAL = 5, OFF = 6 };

typedef void (*LogCallback)(int level, const char* message, void* userdata);

void SetLevel(Level min_level);
Level GetLevel();
void SetCallback(LogCallback cb, void* userdata);

void WriteLog(Level level, const char* file, int line, const std::string& message);

class LogStream {
public:
    LogStream(Level level, const char* file, int line)
        : level_(level), file_(file), line_(line) {}
    ~LogStream() { WriteLog(level_, file_, line_, ss_.str()); }

    template <typename T>
    LogStream& operator<<(const T& value) {
        ss_ << value;
        return *this;
    }

private:
    Level level_;
    const char* file_;
    int line_;
    std::stringstream ss_;
};

}  // namespace logging
}  // namespace sparrow

#ifndef SPARROW_MIN_LOG_LEVEL
#define SPARROW_MIN_LOG_LEVEL ::sparrow::logging::TRACE
#endif

#define SP_LOG(level) \
    for (bool _sp_log_cond_ = (level) >= SPARROW_MIN_LOG_LEVEL; \
         _sp_log_cond_; _sp_log_cond_ = false) \
        ::sparrow::logging::LogStream(level, __FILE__, __LINE__)

#define SP_LOG_TRACE SP_LOG(::sparrow::logging::TRACE)
#define SP_LOG_DEBUG SP_LOG(::sparrow::logging::DEBUG)
#define SP_LOG_INFO  SP_LOG(::sparrow::logging::INFO)
#define SP_LOG_WARN  SP_LOG(::sparrow::logging::WARN)
#define SP_LOG_ERROR SP_LOG(::sparrow::logging::ERROR)
#define SP_LOG_FATAL SP_LOG(::sparrow::logging::FATAL)

#endif  // SPARROW_LOGGING_H_
