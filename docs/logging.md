# Logging

Compile-time and runtime log level filtering. Supports custom callbacks for integration with external log systems.

## API

```cpp
#include "sparrow/logging.h"

// Set minimum log level (default: TRACE)
sp::logging::SetLevel(sp::logging::INFO);

// Built-in macro-based logging
SP_LOG_TRACE("trace message: %d", var);
SP_LOG_DEBUG("debug message");
SP_LOG_INFO("server listening on port %d", port);
SP_LOG_WARN("retry %d/%d", attempt, max_attempts);
SP_LOG_ERROR("connection failed: %s", err);
SP_LOG_FATAL("out of memory");
```

## Compile-time Filtering

Define `SPARROW_MIN_LOG_LEVEL` to strip log calls at compile time:

```cpp
// Only INFO and above are compiled in
#define SPARROW_MIN_LOG_LEVEL sp::logging::INFO
#include "sparrow/logging.h"
```

## Custom Callback

```cpp
void MyCallback(int level, const char* message, void* userdata) {
    FILE* out = static_cast<FILE*>(userdata);
    fputs(message, out);
}

sp::logging::SetCallback(MyCallback, stderr);
// All log output now goes through MyCallback
```

## External Library Integration

Define `SP_LOG_*` macros before including `logging.h` to redirect output:

```cpp
// spdlog
#include <spdlog/spdlog.h>
#define SP_LOG_INFO(...)  SPDLOG_INFO(__VA_ARGS__)
#define SP_LOG_ERROR(...) SPDLOG_ERROR(__VA_ARGS__)
#include "sparrow/logging.h"

// glog
#define SP_LOG_INFO  LOG(INFO)
#define SP_LOG_WARN  LOG(WARNING)
#define SP_LOG_ERROR LOG(ERROR)
#include "sparrow/logging.h"
```

When `SP_LOG_*` is not pre-defined, the built-in `LogStream` is used.

## Log Format (built-in)

```
2025-01-15 14:30:22.456 [INFO ] server listening on port 8080 (main.cc:42)
```
