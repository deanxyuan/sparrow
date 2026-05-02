# RingBuffer

Lock-free SPSC (single-producer, single-consumer) fixed-size ring buffer.

Capacity must be a power of 2. Thread-safe without locks — one thread pushes, one thread pops.

## API

```cpp
#include "sparrow/ring_buffer.h"

// Capacity must be a power of 2
sparrow::RingBuffer<int, 1024> rb;

// Producer: push one item, returns false if full
if (!rb.Push(42)) {
    // buffer full, retry or drop
}

// Consumer: pop one item, returns false if empty
int val;
if (rb.TryPop(&val)) {
    printf("got: %d\n", val);
}

// Query state
bool empty = rb.Empty();
bool full  = rb.Full();
size_t n   = rb.Size();
constexpr size_t cap = rb.capacity();
```

## Example: Producer/Consumer

```cpp
#include "sparrow/ring_buffer.h"
#include <thread>
#include <cstdio>

sparrow::RingBuffer<int, 256> buf;

void producer() {
    for (int i = 0; i < 1000; ) {
        if (buf.Push(i)) ++i;
    }
}

void consumer() {
    int sum = 0, count = 0;
    while (count < 1000) {
        int val;
        if (buf.TryPop(&val)) {
            sum += val;
            ++count;
        }
    }
    printf("sum: %d\n", sum);
}

int main() {
    std::thread t1(producer);
    std::thread t2(consumer);
    t1.join(); t2.join();
}
```
