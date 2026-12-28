# Python Read-Write Lock: The One That Is Missing in threading

| File | What it is |
|---|---|
| `prices.py` | How we want to use a read-write lock: a small price list |
| `one_at_a_time.py` | A normal lock: a reader is alone too |
| `readers_first.py` | A simple read-write lock: readers first. The writer can starve |
| `tickets.py` | "Solution 4" in the video: readers and writers take turns |
| `handoff.py` | "Solution 5" in the video: whoever leaves gives the place to the next one |
| `locks.py` | All the locks by name |
| `who_first.py` | The experiments: who waits, and how long? |
| `greedy.py` | A harder test: one greedy thread comes back at once, without a break |
| `gil.py` | Five readers that compute in pure Python: reading together does not help |
| `check.py` | Stress test: 4 writers and 4 readers |

## Run

Python 3.6 or newer. Only the standard library.

```
python3 prices.py
python3 who_first.py handoff
python3 greedy.py handoff
python3 check.py handoff
python3 gil.py
```

`who_first.py`, `greedy.py` and `check.py` need the name of a lock: `one`, `readers`, `tickets` or `handoff`.

## Results

Python 3.14.11, the standard build with the GIL, Linux, 8 CPUs. Your times will differ.

| Lock | 5 readers, 100 ms each | Writer waits, busy readers | Reader waits, busy writers | Reader waits, greedy writer | Writer waits, greedy reader |
|---|---|---|---|---|---|
| `one` | **501 ms** | 131 ms | 130 ms | 30 ms | 30 ms |
| `readers` | 103 ms | **1918 ms** | 131 ms | **1987 ms** | **1988 ms** |
| `tickets` | 105 ms | 30 ms | 30 ms | **1986 ms** | **1985 ms** |
| `handoff` | 102 ms | 30 ms | 30 ms | 30 ms | 30 ms |

The test with a greedy thread is a race for `readers` and `tickets`, so the result can change from run to run. With
`readers`, the reader's wait for busy writers changes too: we saw 30 to 533 ms.

The whole `check.py` program takes about 0.2 s with `tickets` and 0.6 s with `handoff`.

## Good to know

- In the standard build, a read-write lock helps only if the readers wait for something, such as a disk or a network.
  Readers that compute in pure Python need the GIL, so they run one at a time.
- We did not measure the free-threaded build, without the GIL.
- A thread that is already reading must not take the read lock again. If a writer comes in between, both wait forever.
- If you want to use one lock from this directory, take `handoff.py`. A normal `threading.Lock` is often enough.
