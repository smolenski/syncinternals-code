# Go sync.RWMutex: How Readers and Writers Take Turns

| File | What it is |
|---|---|
| `prices/prices.go` | How to use `sync.RWMutex`: a small price list |
| `rw/main.go` | The experiments: who waits, and how long? With three busy goroutines, and with one greedy goroutine that comes back at once, without a break |
| `rw/readers_first.go` | A simple lock: readers first. The writer can starve |
| `rw/tickets.go` | "Solution 4" in the video: our own lock, readers and writers take turns |
| `rw/handoff.go` | "Solution 5" in the video: whoever leaves gives the place to the next one |
| `rw/check_test.go` | Stress test: 4 writers and 4 readers |
| `trap/trap.go` | A deadlock: one goroutine takes the read lock twice. **Wrong on purpose** |

## Build and run

Go 1.25 or newer, because we use `wg.Go`. Only the standard library.

```
go run prices/prices.go
go run trap/trap.go
cd rw
go run .
go test -race -v
```

The race detector needs cgo and a C compiler.

## Results

Go 1.27.5, Linux, 8 CPUs. Your times will differ.

| Lock | 5 readers, 100 ms each | Writer waits, busy readers | Reader waits, busy writers | Reader waits, greedy writer | Writer waits, greedy reader |
|---|---|---|---|---|---|
| `readers_first.go` | 100 ms | **1914 ms** | 31 ms | usually **about 1990 ms** | **about 1990 ms** |
| `sync.RWMutex` | 100 ms | 31 ms | 30 ms | 30 ms | 30 ms |
| `tickets.go` | 100 ms | 32 ms | 30 ms | **about 1990 ms** | **about 1990 ms** |
| `handoff.go` | 100 ms | 31 ms | 31 ms | 30 ms | 30 ms |

The test with a greedy goroutine is a race for `readers_first.go` and `tickets.go`, so the result can change from run to
run: once, the reader got into `readers_first.go` after 1589 ms.

## Good to know

- `sync.RWMutex`: if a writer is waiting, new readers wait. The documentation promises this.
- When the writer leaves, all the waiting readers go in before the next writer. This is how the code works today, not a promise.
- The same goroutine must not take the read lock twice. If a writer comes in between, both wait forever.
- Our own locks are made for learning. In your program, use `sync.RWMutex`.
