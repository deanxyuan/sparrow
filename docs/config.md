# IniConfig

INI-style configuration file parser. Supports sections, key-value pairs, and typed accessors.

## File Format

```ini
[server]
host = localhost
port = 8080
debug = true

[log]
level = debug
path = /var/log/app.log
```

- Section names are enclosed in `[brackets]`
- Keys and values are separated by `=`
- Whitespace around keys and values is trimmed
- Lines starting with `#` or `;` are comments
- Blank lines are ignored

## API

```cpp
#include "sparrow/config.h"

sp::IniConfig cfg;

// Parse from file
std::string error;
if (!cfg.LoadFile("app.conf", &error)) {
    fprintf(stderr, "config error: %s\n", error.c_str());
    return 1;
}

// Parse from string
cfg.ParseString("[db]\nhost=127.0.0.1\nport=5432");

// Typed access with defaults
std::string host = cfg.GetString("server", "host", "0.0.0.0");
int port        = cfg.GetInt("server", "port", 80);
bool debug      = cfg.GetBool("server", "debug", false);

// Check existence
if (cfg.HasSection("server") && cfg.HasKey("server", "host")) {
    // ...
}

// Enumerate
for (const auto& sec : cfg.Sections()) {
    for (const auto& key : cfg.Keys(sec)) {
        printf("[%s] %s = %s\n", sec.c_str(), key.c_str(),
               cfg.GetString(sec, key).c_str());
    }
}
```
