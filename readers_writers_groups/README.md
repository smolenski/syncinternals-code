# Readers-Writers Problem, the Simple Way: One Waiting Room and Tickets

The video uses pseudocode. This is the C++ version that we measured.

| File | What it is |
|---|---|
| `one_at_a_time.h` | Lock 1: only one thread inside, reader or writer |
| `groups.h` | Lock 2: one waiting room and tickets, the lock from this video |
| `two_rooms.h` | Lock 3: two waiting rooms and tickets, more effective but longer |
| `compare.cpp` | 5 readers together; a writer among busy readers; a waiting group |
| `timeline.cpp` | When does each reader go in? How long does a late reader wait? How many reads in 2 seconds? |
| `check.cpp` | Stress test: 4 writers and 4 readers |

## Build and run

You need a C++20 compiler. The `-include` option chooses the lock: `one_at_a_time.h`, `groups.h` or `two_rooms.h`.

```
g++ -std=c++20 -pthread -include groups.h compare.cpp -o compare
./compare

g++ -std=c++20 -pthread -include groups.h timeline.cpp -o timeline
./timeline

g++ -std=c++20 -pthread -O2 -include groups.h check.cpp -o check
./check
```

## Results

GCC 16.2, Linux, 8 CPUs. Your times will differ.

| Lock | 5 readers, 100 ms each | Writer waited | Reads in 2 seconds |
|---|---|---|---|
| `one_at_a_time.h` | 501 ms | 101 ms | 42 |
| `groups.h` | 200 ms | 50 ms | 61 |
| `two_rooms.h` | 100 ms | 30 ms | 99 |

## Good to know

- With `groups.h`, a reader who comes late waits for the next group, even if there is no writer.
- With all three locks, a waiting thread can be overtaken by a new one. We assume that this does not happen forever.
- The same thread must not start reading twice. It can block itself forever.
