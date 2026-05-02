//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#ifndef SPARROW_LOGGING_H_
#define SPARROW_LOGGING_H_

#include <sstream>
#include <string>

namespace sp {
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
        : file_(file), level_(level), line_(line) {}
    ~LogStream() { WriteLog(level_, file_, line_, ss_.str()); }

    LogStream(const LogStream&) = delete;
    LogStream& operator=(const LogStream&) = delete;

    template <typename T>
    LogStream& operator<<(const T& value) {
        ss_ << value;
        return *this;
    }

private:
    std::stringstream ss_;
    const char* file_;
    Level level_;
    int line_;
};

}  // namespace logging
}  // namespace sp

#ifndef SPARROW_MIN_LOG_LEVEL
#define SPARROW_MIN_LOG_LEVEL ::sp::logging::TRACE
#endif

#define SP_LOG(level) \
    for (bool _sp_log_cond_ = (level) >= SPARROW_MIN_LOG_LEVEL; \
         _sp_log_cond_; _sp_log_cond_ = false) \
        ::sp::logging::LogStream(level, __FILE__, __LINE__)

#ifndef SP_LOG_TRACE
#define SP_LOG_TRACE SP_LOG(::sp::logging::TRACE)
#endif
#ifndef SP_LOG_DEBUG
#define SP_LOG_DEBUG SP_LOG(::sp::logging::DEBUG)
#endif
#ifndef SP_LOG_INFO
#define SP_LOG_INFO  SP_LOG(::sp::logging::INFO)
#endif
#ifndef SP_LOG_WARN
#define SP_LOG_WARN  SP_LOG(::sp::logging::WARN)
#endif
#ifndef SP_LOG_ERROR
#define SP_LOG_ERROR SP_LOG(::sp::logging::ERROR)
#endif
#ifndef SP_LOG_FATAL
#define SP_LOG_FATAL SP_LOG(::sp::logging::FATAL)
#endif

#endif  // SPARROW_LOGGING_H_
