# Args

Command-line argument parser. Define typed options, then parse `argc/argv`. Returns mutable references so callers can read parsed values directly.

## API

```cpp
#include "sparrow/args.h"

sparrow::Args args("My Program — does something useful");

int& port        = args.Int("--port", 8080, "listen port");
double& timeout  = args.Double("--timeout", 5.0, "request timeout");
std::string& log = args.String("--log", "/tmp/app.log", "log file path");
bool& verbose    = args.Flag("--verbose", "enable verbose output");

if (!args.Parse(argc, argv)) {
    args.PrintHelp();
    return 1;
}

printf("port=%d timeout=%.1f log=%s verbose=%d\n",
       port, timeout, log.c_str(), verbose);

// Remaining positional arguments
for (const auto& a : args.Rest()) {
    printf("positional: %s\n", a.c_str());
}
```

## Option Formats

| Syntax | Example |
|--------|---------|
| `--key=value` | `--port=9090` |
| `--key value` | `--port 9090` |
| `--flag` | `--verbose` |
| `-h` / `--help` | prints help and returns false |

## Build Help Text

```cpp
std::string help = args.Help();
// My Program — does something useful
//
// Usage: ./myapp [options]
//
// Options:
//   -h, --help         Show this help
//   --port=<int>       listen port
//   --timeout=<double> request timeout
//   --log=<string>     log file path
//   --verbose          enable verbose output
```
