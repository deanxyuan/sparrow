# sparrow

> Lightweight C++11 utility library — 25 self-contained modules for everyday development.

[![C/C++](https://img.shields.io/badge/C%2FC%2B%2B-11-blue.svg)](https://isocpp.org/)
[![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20macOS%20%7C%20Windows-lightgrey.svg)]()
[![License](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](LICENSE)

Zero external runtime dependencies. Each module can be used independently.

## Quick Start

```cpp
#include <sparrow/json.h>
#include <sparrow/hash.h>
#include <sparrow/path.h>

// JSON
auto doc = sp::Json::Parse("{\"name\":\"sparrow\",\"version\":\"0.5.0\"}");
std::string name = doc["name"].AsString();

// Hashing
sp::MD5 md5;
md5.Update(data, len);
unsigned char digest[sp::MD5::DigestSize()];
md5.Finish(digest);

// Path
std::string p = sp::path::Join("/usr", "local/bin");
std::string base = sp::path::Basename(p);
```

## Module Index

### Strings & Formatting

| Header | Key API |
|--------|---------|
| `format.h` | `Format("{}"), Asprintf, StringSplit, ToUpper/ToLower, StartsWith, EndsWith, hex/unhex` |
| `str.h` | `StrCat, StrJoin, StrReplace, Contains, SplitInto, ToNumber, ToString` |

### JSON

| Header | Key API |
|--------|---------|
| `json.h` | `Json::Parse, Dump, operator[], AsInt/AsString/AsBool, Set, Push, iterators` |

### Encoding & Hashing

| Header | Key API |
|--------|---------|
| `base64.h` | `Base64Encode, Base64Decode, Base64UrlEncode, Base64UrlDecode` |
| `hash.h` | `hash32, hash64, MD5, SHA1, SHA256, Crc16, Crc32` — streaming + one-shot |

### File & Path

| Header | Key API |
|--------|---------|
| `fs.h` | `BaseFile` — cross-platform file I/O |
| `path.h` | `Join, Dirname, Basename, Extension, Normalize, IsAbsolute` |

### Time

| Header | Key API |
|--------|---------|
| `date.h` | `DateTimeString, GetCurrentMilliseconds, NowMs, NowUs, Sleep` |
| `timer.h` | `StopWatch, Deadline, ScopedTimer` |

### System

| Header | Key API |
|--------|---------|
| `sysinfo.h` | `GetPID, GetTID, GetCPUCount, GetHostname, GetProcessDirectory, GetHomeDirectory, GetEnv, ErrorDescription` |
| `random.h` | `RandomInt, RandomDouble, RandomString, RandomBytes, Shuffle` |
| `logging.h` | `SP_LOG_INFO, SP_LOG_WARN, SP_LOG_ERROR, SetLevel, SetCallback` (overridable for spdlog/glog) |

### Configuration & CLI

| Header | Key API |
|--------|---------|
| `config.h` | `IniConfig::LoadFile, GetString, GetInt, GetDouble, GetBool` |
| `args.h` | `Args::Int, Args::String, Args::Flag, Parse, Help` |

### Concurrency

| Header | Key API |
|--------|---------|
| `thread_pool.h` | `ThreadPool::Submit(fn, args...) -> std::future` |
| `sync.h` | `Latch, Semaphore, OnceFlag` |
| `ring_buffer.h` | `RingBuffer<T, N>::Push, TryPop` — lock-free SPSC |

### Data Structures

| Header | Key API |
|--------|---------|
| `result.h` | `Result<T,E>::Ok, Err, Value, ValueOr` — Rust-like Result |
| `lru_cache.h` | `LRUCache<K,V>::Put, Get, Contains` |
| `enum_reflect.h` | `SPARROW_ENUM3(Name, A, B, C)` — ToString/FromString/Values |
| `text_reader.h` | `TextFileReader, TextDataReader` — line-by-line iteration |

### Other

| Header | Key API |
|--------|---------|
| `url.h` | `URL::Parse, Scheme, Host, Port, Path, QueryParams, UrlEncode, UrlDecode` |
| `uuid.h` | `UUID::Generate, ToString, FromString, IsValid` |
| `compression.h` | `GzipCompress, GzipDecompress` (optional, `-DENABLE_COMPRESSION=ON`) |
| `pp.h` | `SP_PP_REPEAT, SP_PP_ENUM_PARAMS, SP_PP_ENUM_BINARY_PARAMS, SP_PP_INC/DEC, SP_PP_IF` (limit 128) |
| `common.h` | `Buffer` (RAII for sp_buffer_t), `FileHandleGuard` |

## Build

```shell
# Quick build
./build.sh -j $(nproc)

# Release + clean
./build.sh -c -t Release

# Static library with tests
./build.sh -s --tests

# Or manually:
mkdir build && cd build
cmake .. && cmake --build . --parallel $(nproc)
ctest  # 22 test suites
```

Requirements: CMake 3.13+, C++11 compiler (GCC, Clang, MSVC).

## Examples

### JSON

```cpp
#include <sparrow/json.h>

// Parse
auto doc = sp::Json::Parse("{\"items\":[1,2,3],\"ok\":true}");

// Type-safe access
for (const auto& item : doc["items"]) {
    int v = item.AsInt();
}
bool ok = doc["ok"].AsBool();

// Build
auto obj = sp::Json::Object();
obj.Set("name", sp::Json::String("sparrow"));
obj.Set("count", sp::Json::Int(42));
std::string s = obj.Dump();  // {"name":"sparrow","count":42}
```

### Hash streaming

```cpp
#include <sparrow/hash.h>

sp::SHA256 h;
h.Update(chunk1, len1);
h.Update(chunk2, len2);
unsigned char digest[sp::SHA256::DigestSize()];
h.Finish(digest);

// One-shot
sp::SHA256::Compute(data, len, digest);
```

### Logging (with external library override)

```cpp
// Default: built-in LogStream << streaming
#include <sparrow/logging.h>
SP_LOG_INFO << "server listening on port " << port;

// Override with spdlog:
#define SP_LOG_INFO(...)  SPDLOG_INFO(__VA_ARGS__)
#define SP_LOG_ERROR(...) SPDLOG_ERROR(__VA_ARGS__)
#include <sparrow/logging.h>
SP_LOG_INFO("server listening on port {}", port);
```

### Thread Pool

```cpp
#include <sparrow/thread_pool.h>

sp::ThreadPool pool(4);
auto fut = pool.Submit([](int a, int b) { return a + b; }, 3, 4);
int result = fut.get();  // 7
```

### Preprocessor metaprogramming

```cpp
#include <sparrow/pp.h>

// Generate N template parameters
template <SP_PP_ENUM_PARAMS(4, typename T)>
struct Tuple {};

// Repeat macro N times
#define DECLARE_FIELD(z, data) int field##z;
SP_PP_REPEAT(8, DECLARE_FIELD, _)  // int field0; int field1; ... int field7;
```

### System info

```cpp
#include <sparrow/sysinfo.h>

std::string home = sp::GetHomeDirectory();
std::string exe_dir = sp::GetProcessDirectory();
int cpus = sp::GetCPUCount();
uint32_t pid = sp::GetPID();
```

## Design

- **Zero external runtime dependencies** — C++11 standard library + POSIX/Win32 syscalls only
- **Header-first** — simple functions inline; complex modules use C core + C++ wrapper pattern
- **Self-contained** — each module can be used independently
- **Cross-platform** — Linux, macOS, Windows

## License

Apache License 2.0 — see [LICENSE](LICENSE).

Third-party code (`src/hash/{md5,sha1,crc32}.c`, `src/json.c`) retains its original license.
