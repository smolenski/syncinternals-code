# C++ std::shared_mutex: Who Goes First, Readers or Writers?

| File | What it is |
|---|---|
| `prices.cpp` | How to use `std::shared_mutex`: a small price list |
| `who_first.cpp` | Three experiments: who waits, and how long? |
| `check.cpp` | Stress test: 4 writers and 4 readers |
| `std_lock.h` | Lock 1: `std::shared_mutex` |
| `writers_first.h` | Lock 2: pthread read-write lock, writers first (only Linux with glibc) |
| `tickets.h` | Lock 3: our own lock, readers and writers take turns |

## Build and run

You need a C++20 compiler. The `-include` option chooses the lock: `std_lock.h`, `writers_first.h` or `tickets.h`.

```
g++ -std=c++20 -pthread prices.cpp -o prices
./prices

g++ -std=c++20 -pthread -include tickets.h who_first.cpp -o who_first
./who_first

g++ -std=c++20 -pthread -O2 -include tickets.h check.cpp -o check
./check
```

## Results

GCC 16.2, glibc 2.44, Linux, 8 CPUs. Your times will differ.

| Lock | 5 readers, 100 ms each | Writer waits, busy readers | Reader waits, busy writers |
|---|---|---|---|
| `std_lock.h` | 100 ms | **1927 ms** | 31 ms |
| `writers_first.h` | 100 ms | 30 ms | **1993 ms** |
| `tickets.h` | 100 ms | 30 ms | 30 ms |

## Good to know

- The C++ standard does not say who goes first in `std::shared_mutex`. Other systems may choose differently.
- With `tickets.h`, a waiting thread can still be overtaken by a new one. We assume that this does not happen forever.
- The same thread must not take the read lock twice. With `writers_first.h` and `tickets.h` it can block itself forever;
  with `std::shared_mutex` it is undefined behavior.
