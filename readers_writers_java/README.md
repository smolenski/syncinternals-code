# Java ReentrantReadWriteLock: Default or Fair?

| File | What it is |
|---|---|
| `Prices.java` | How to use `ReentrantReadWriteLock`: a small price list |
| `RW.java` | What every lock in our tests can do, and how to choose one by name |
| `WhoFirst.java` | The experiments: who waits, and how long? How many waiting readers go in together? |
| `Barging.java` | A harder test: one greedy thread comes back at once, without a break |
| `Tickets.java` | "Solution 4" in the video: our own lock, readers and writers take turns |
| `Handoff.java` | "Solution 5" in the video: whoever leaves gives the place to the next one |
| `Check.java` | Stress test: 4 writers and 4 readers |
| `Upgrade.java` | A trap: a thread with the read lock asks for the write lock. **Wrong on purpose** |

## Build and run

Java 14 or newer. Only the standard library.

```
javac *.java
java Prices
java WhoFirst default
java Barging default
java Check default
java Upgrade
```

`WhoFirst`, `Barging` and `Check` need the name of a lock: `default`, `fair`, `tickets` or `handoff`.

## Results

Java 17.0.12, Linux, 8 CPUs. Typical times from 12 runs. Your times will differ.

| Lock | 5 readers, 100 ms each | Writer waits, busy readers | Reader waits, busy writers | Reader waits, greedy writer | Writer waits, greedy reader | Waiting readers together |
|---|---|---|---|---|---|---|
| `default` | 106 ms | 31 ms | 130 ms | **1986 ms** | 30 ms | 1 of 5 |
| `fair` | 104 ms | 30 ms | 131 ms | 30 ms | 30 ms | 1 of 5 |
| `tickets` | 104 ms | 31 ms | 30 ms | **1985 ms** | **1985 ms** | 5 of 5 |
| `handoff` | 106 ms | 31 ms | 30 ms | 30 ms | 30 ms | 5 of 5 |

The test with a greedy thread is a race for `default` and `tickets`, so the result can change from run to run.

The whole `Check` program takes about 0.10 s with `default`, 0.46 s with `fair`, 0.08 s with `tickets` and 0.27 s with
`handoff`.

## Good to know

- The default mode lets a writer jump the queue. The documentation says that it may postpone a thread indefinitely.
- The fair mode is `new ReentrantReadWriteLock(true)`. Nobody jumps the queue, but it is slower when many threads use the lock.
- A thread with the write lock may take the read lock. A thread with the read lock must not ask for the write lock: it
  waits for itself forever. Unlock first, take the write lock, and check the data again.
- `Tickets` and `Handoff` are not reentrant: taking the read lock twice can be a deadlock.
- Our own locks are made for learning. In your program, use `ReentrantReadWriteLock`.
