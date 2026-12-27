# Readers-Writers Problem: Build a Fair Read-Write Lock, Step by Step

The video uses pseudocode. This is the C++ version that we measured. The names are the same as in the pseudocode.

| File | What it is |
|---|---|
| `one_at_a_time.h` | Solution 1: only one thread inside, reader or writer |
| `readers_together.h` | Solution 2: readers enter together, but the writer can starve |
| `writer_waiting.h` | Solution 3: respect the waiting writer, but only one of the waiting readers goes in |
| `tickets.h` | Solution 4: the first reader invites the others with tickets |
| `handoff.h` | Solution 5: handoff. Whoever leaves gives the place to the next one, and who waits goes in only with a ticket |
| `compare.cpp` | The three experiments: 5 readers together; a writer among busy readers; a waiting group |
| `greedy.cpp` | The harder test: a greedy thread leaves and comes back at once, without a break. How long does a guest wait? |
| `check.cpp` | Stress test: 4 writers and 4 readers |

## Build and run

You need a C++20 compiler. The `-include` option chooses the lock: `one_at_a_time.h`, `readers_together.h`,
`writer_waiting.h`, `tickets.h` or `handoff.h`.

```
g++ -std=c++20 -pthread -include handoff.h compare.cpp -o compare
./compare

g++ -std=c++20 -pthread -include handoff.h greedy.cpp -o greedy
./greedy

g++ -std=c++20 -pthread -O2 -include handoff.h check.cpp -o check
./check
```

## Results

GCC 16.2, Linux, 8 CPUs. Your times will differ.

| Solution | Lock | 5 readers, 100 ms each | Writer waited | Readers let in together | Reader waited, greedy writer | Writer waited, greedy reader |
|---|---|---|---|---|---|---|
| 1 | `one_at_a_time.h` | 501 ms | 101 ms | 1 of 5 | 1988 ms | 1987 ms |
| 2 | `readers_together.h` | 100 ms | 1945 ms | 5 of 5 | 1988 ms | 1987 ms |
| 3 | `writer_waiting.h` | 100 ms | 30 ms | 1 of 5 | 1988 ms | 1987 ms |
| 4 | `tickets.h` | 100 ms | 30 ms | 5 of 5 | 1988 ms | 1987 ms |
| 5 | `handoff.h` | 100 ms | 30 ms | 5 of 5 | 30 ms | 30 ms |

The test with a greedy thread is a race, so the results of solutions 1-4 can change from run to run.

## Good to know

- With `readers_together.h`, the writer waits until the readers stop coming. This is starvation.
- With solutions 1, 3 and 4, a waiting thread can be overtaken by a new one. We assume that this does not happen forever.
  A greedy thread breaks this assumption.
- Solution 5 does not need it. One small assumption is left: when many writers wait, each of them is woken some day.
  The price is speed: with very short work, `check` took about twice as long as with solution 4.
- `check` should print `bad reads: 0`. A test like this can find a bug, but it cannot prove that there are no bugs.
- The same thread must not start reading twice. It can block itself forever.
