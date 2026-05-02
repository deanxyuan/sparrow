# ThreadPool

Fixed-size thread pool that executes submitted tasks and returns results via `std::future`.

## API

```cpp
#include "sparrow/thread_pool.h"

// Create pool. 0 = auto-detect (hardware_concurrency, fallback to 4)
sparrow::ThreadPool pool(4);

// Submit a callable, get a future
auto fut = pool.Submit([](int a, int b) {
    return a + b;
}, 3, 4);
printf("result: %d\n", fut.get());  // 7

// Submit with no arguments
auto fut2 = pool.Submit([]() { return 42; });

// Query pool size
printf("threads: %zu\n", pool.Size());
```

## Example: Parallel Work

```cpp
#include "sparrow/thread_pool.h"
#include <vector>
#include <cstdio>

int main() {
    sparrow::ThreadPool pool;
    std::vector<std::future<int>> results;

    for (int i = 0; i < 100; ++i) {
        results.push_back(pool.Submit([i]() {
            // simulate work
            int sum = 0;
            for (int j = 0; j < i * 1000; ++j) sum += j;
            return sum;
        }));
    }

    for (auto& r : results) {
        r.get();  // wait for each to finish
    }
    printf("all done\n");
}
```

## Lifecycle

The destructor joins all threads. Pending tasks in the queue are drained first, then workers exit. Submitted tasks that haven't started may not execute.

## Notes

- `Submit` accepts any callable and arguments, returns `std::future<ReturnType>`
- Task arguments are captured by value (via `std::bind` + `std::forward`)
- Use `std::ref()` or `std::cref()` to pass by reference
```
