# Readers-Writers Problem: Build a Fair Read-Write Lock, Step by Step

The video uses pseudocode. This is the C++ version that we measured. The names are the same as in the pseudocode.

| File | What it is |
|---|---|
| `one_at_a_time.h` | Solution 1: only one thread inside, reader or writer |
| `readers_together.h` | Solution 2: readers enter together, but the writer can starve |
| `writer_waiting.h` | Solution 3: respect the waiting writer, but only one of the waiting readers goes in |
| `tickets.h` | Solution 4: the first reader invites the others with tickets |
| `compare.cpp` | The three experiments: 5 readers together; a writer among busy readers; a waiting group |
| `check.cpp` | Stress test: 4 writers and 4 readers |

## Build and run

You need a C++20 compiler. The `-include` option chooses the lock: `one_at_a_time.h`, `readers_together.h`,
`writer_waiting.h` or `tickets.h`.

```
g++ -std=c++20 -pthread -include tickets.h compare.cpp -o compare
./compare

g++ -std=c++20 -pthread -O2 -include tickets.h check.cpp -o check
./check
```

## Results

GCC 16.2, Linux, 8 CPUs. Your times will differ.

| Solution | Lock | 5 readers, 100 ms each | Writer waited | Readers let in together |
|---|---|---|---|---|
| 1 | `one_at_a_time.h` | 501 ms | 101 ms | 1 of 5 |
| 2 | `readers_together.h` | 100 ms | 1945 ms | 5 of 5 |
| 3 | `writer_waiting.h` | 100 ms | 30 ms | 1 of 5 |
| 4 | `tickets.h` | 100 ms | 30 ms | 5 of 5 |

## Good to know

- With `readers_together.h`, the writer waits until the readers stop coming. This is starvation.
- With the other three locks, a waiting thread can be overtaken by a new one. We assume that this does not happen forever.
- `check` should print `bad reads: 0`. A test like this can find a bug, but it cannot prove that there are no bugs.
- The same thread must not start reading twice. It can block itself forever.
