# sparrow

> Lightweight C++11 utility library — high-frequency functions and classes for everyday development.

[![C/C++](https://img.shields.io/badge/C%2FC%2B%2B-11-blue.svg)](https://isocpp.org/)
[![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20macOS%20%7C%20Windows-lightgrey.svg)]()
[![License](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](LICENSE)

**sparrow** is a cross-platform collection of small, self-contained C++ utilities. Each module solves one common problem and can be used independently. Zero external runtime dependencies.

## Quick Start

```cpp
#include <sparrow/str.h>
#include <sparrow/random.h>
#include <sparrow/path.h>

// String operations
std::string s = sparrow::StrCat("Hello", " ", "World");        // "Hello World"
bool found = sparrow::Contains(s, "World");                    // true
int val = 0;
sparrow::ToNumber("42", &val);                                 // val = 42

// Random numbers
int dice = sparrow::RandomInt(1, 6);
std::string token = sparrow::RandomString(32);

// Path manipulation
std::string p = sparrow::path::Join("/usr", "local/bin");      // "/usr/local/bin"
std::string name = sparrow::path::Basename(p);                  // "bin"
std::string ext = sparrow::path::Extension("file.txt");         // ".txt"
```

## Module Index

### Strings & Formatting

| Header | Key API | Description |
|--------|---------|-------------|
| `format.h` | `Format("{}"), Asprintf, StringSplit, ToUpper/ToLower, StartsWith, EndsWith, hex/unhex` | Printf-style and Python-style formatting |
| `str.h` | `StrCat, StrJoin, StrReplace, Contains, SplitInto, ToNumber, ToString` | String manipulation utilities |

### File & Path

| Header | Key API | Description |
|--------|---------|-------------|
| `fs.h` | `BaseFile` class: `Init, Read, Write, SetPosition` | Cross-platform file I/O |
| `path.h` | `Join, Dirname, Basename, Extension, Normalize, IsAbsolute` | Path string manipulation (no FS access) |

### Encoding & Hashing

| Header | Key API | Description |
|--------|---------|-------------|
| `base64.h` | `Base64Encode, Base64Decode, Base64UrlEncode, Base64UrlDecode` | Base64 / Base64URL (C++ wrapper) |
| `hash.h` | `hash32, MD5, SHA-1, SHA-256, CRC16, CRC32` | Cryptographic and non-crypto hashes |

### Time & Random

| Header | Key API | Description |
|--------|---------|-------------|
| `date.h` | `DateTimeString, GetCurrentMilliseconds, GetMonotonicNanoseconds` | Date/time formatting and timestamps |
| `timer.h` | `StopWatch, Deadline, ScopedTimer` | Performance measurement and deadlines |
| `random.h` | `RandomInt, RandomDouble, RandomString, RandomBytes, Shuffle` | Thread-safe random generation |

### System & Logging

| Header | Key API | Description |
|--------|---------|-------------|
| `sysinfo.h` | `GetPID, GetTID, GetEnv, SetEnv, ErrorDescription` | OS-level information |
| `logging.h` | `SP_LOG_INFO, SP_LOG_WARN, SP_LOG_ERROR, SetLevel, SetCallback` | Lightweight leveled logging |

### Configuration & CLI

| Header | Key API | Description |
|--------|---------|-------------|
| `config.h` | `Config::LoadFile, GetString, GetInt, GetDouble, GetBool` | INI file parser |
| `args.h` | `Args::Int, Args::String, Args::Flag, Parse, Help` | Command-line argument parser |

### UUID & URL

| Header | Key API | Description |
|--------|---------|-------------|
| `uuid.h` | `UUID::Generate, ToString, FromString, IsValid` | RFC 4122 v4 UUID generation |
| `url.h` | `URL::Parse, Scheme, Host, Port, Path, QueryParams, UrlEncode` | URL parsing and encoding |

### Concurrency

| Header | Key API | Description |
|--------|---------|-------------|
| `thread_pool.h` | `ThreadPool::Submit(fn, args...) -> future` | Fixed-size thread pool |
| `sync.h` | `Latch, Semaphore, OnceFlag` | Synchronization primitives (C++20 backports) |
| `ring_buffer.h` | `RingBuffer<T, N>::Push, TryPop` | Lock-free SPSC ring buffer |

### Data Structures

| Header | Key API | Description |
|--------|---------|-------------|
| `result.h` | `Result<T,E>::Ok, Err, Value, ValueOr, OrElse` | Rust-like Result type |
| `lru_cache.h` | `LRUCache<K,V>::Put, Get, Contains, Erase` | LRU eviction cache |
| `enum_reflect.h` | `SPARROW_ENUM3(Name, A, B, C) -> ToString/FromString/Values/Count` | Enum reflection macros |
| `text_reader.h` | `TextFileReader, TextDataReader` | Line-by-line text iteration |

### Compression

| Header | Key API | Description |
|--------|---------|-------------|
| `compression.h` | `GzipCompress, GzipDecompress, ZlibCompress, ZlibDecompress` | gzip/zlib compression (optional, `-DENABLE_COMPRESSION=ON`) |

## Build

```shell
mkdir build && cd build
cmake ..
cmake --build . --parallel $(nproc)

# Static library
cmake -DBUILD_SHARED_LIBRARY=OFF ..

# Enable compression module (requires zlib)
cmake -DENABLE_COMPRESSION=ON ..
```

Requirements: CMake 3.13+, C++11 compiler.

## Design Principles

- **Zero external runtime dependencies** — C++11 standard library + POSIX/Win32 syscalls only
- **Header-first** — simple functions are inline header-only; complex modules use a C core + C++ wrapper pattern
- **Self-contained** — each module can be used independently, no forced bundling
- **Cross-platform** — Linux, macOS, Windows (GCC, Clang, MSVC)

## Example: Logging

```cpp
#include <sparrow/logging.h>

int main() {
    // Default: writes to stderr with timestamps
    SP_LOG_INFO << "server starting on port " << 8080;

    // Redirect to custom callback
    sparrow::logging::SetCallback([](int level, const char* msg, void*) {
        // send to your logging system
    }, nullptr);

    // Compile-time filtering: define SPARROW_MIN_LOG_LEVEL before include
    // Runtime filtering:
    sparrow::logging::SetLevel(sparrow::logging::WARN);
}
```

## Example: Config

```cpp
#include <sparrow/config.h>

sparrow::Config cfg;
cfg.LoadFile("app.ini");

std::string host = cfg.GetString("server", "host", "localhost");
int port = cfg.GetInt("server", "port", 8080);
bool debug = cfg.GetBool("log", "debug", false);
```

## Example: Thread Pool

```cpp
#include <sparrow/thread_pool.h>

sparrow::ThreadPool pool(4);

// Submit tasks and collect futures
std::vector<std::future<int>> results;
for (int i = 0; i < 100; i++) {
    results.push_back(pool.Submit([](int n) { return n * n; }, i));
}
for (auto& f : results) {
    int squared = f.get();
}
```

## Running Tests

```shell
cmake -S . -B build && cmake --build build
cd build && ctest
# 18 test suites, 100% pass
```

Tests use a lightweight framework (`test/util/testutil.h`) with `TEST`, `TEST_F`, and `ASSERT_EQ` macros.

## License

Apache License 2.0 — see [LICENSE](LICENSE).
