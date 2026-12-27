# Rust RwLock: Who Goes First, Readers or Writers?

| File | What it is |
|---|---|
| `prices.rs` | How to use `RwLock`: a small price list |
| `wrong_guard.rs` | A reader tries to write. **Does not compile, on purpose** |
| `who_first.rs` | Three experiments: who waits, and how long? |
| `greedy.rs` | The harder test: one greedy thread comes back at once, without a break. How long does a guest wait? |
| `check.rs` | Stress test: 4 writers and 4 readers |
| `trap.rs` | A deadlock: `match` keeps the read lock. **Wrong on purpose**, stop it with Ctrl+C |
| `trap_fixed.rs` | The same program, repaired |
| `rw.rs` | Module: what every lock in our tests can do, and lock 1: `std::sync::RwLock` |
| `tickets.rs` | Module, lock 2 ("solution 4" in the video): our own lock, readers and writers take turns |
| `handoff.rs` | Module, lock 3 ("solution 5" in the video): whoever leaves gives the place to the next one |

## Build and run

Only the standard library, no crates. `rustc` finds the modules in the same directory.

```
rustc --edition 2024 -O prices.rs && ./prices
rustc --edition 2024 -O who_first.rs && ./who_first
rustc --edition 2024 -O greedy.rs && ./greedy
rustc --edition 2024 -O check.rs && ./check
rustc --edition 2024 -O trap.rs && ./trap
rustc --edition 2024 -O trap_fixed.rs && ./trap_fixed
```

## Results

Rust 1.100.1, Linux, 8 CPUs. Your times will differ.

| Lock | 5 readers, 100 ms each | Writer waits, busy readers | Reader waits, busy writers | Reader waits, greedy writer | Writer waits, greedy reader |
|---|---|---|---|---|---|
| `std::sync::RwLock` | 101 ms | 30 ms | **1987 ms** | usually **about 1990 ms** | **about 1990 ms** |
| `tickets.rs` | 100 ms | 30 ms | 30 ms | **about 1990 ms** | **about 1990 ms** |
| `handoff.rs` | 100 ms | 30 ms | 30 ms | 30 ms | 30 ms |

The test with a greedy thread is a race for the first two locks, so the result can change from run to run. With
`std::sync::RwLock` and a greedy writer, the reader was lucky in 2 of our 14 runs: it waited 81 ms and 533 ms.

## Good to know

- The documentation of `RwLock` does not promise an order: it depends on the operating system.
- The same thread must not lock twice. It can block itself forever, or panic.
- Our two locks are made for learning. If the work panics, they stay closed. A real lock unlocks in `Drop`.
