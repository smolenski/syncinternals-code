import sys
import threading

from locks import LOCKS

N = 20_000  # operations per thread
lock = LOCKS[sys.argv[1]]()
a = b = 0  # writers keep them equal
bad = 0  # only changed under bad_lock
bad_lock = threading.Lock()


def writer():
    global a, b
    for _ in range(N):
        with lock.write():
            a += 1
            b += 1


def reader():
    global bad
    for _ in range(N):
        with lock.read():
            if a != b:
                with bad_lock:
                    bad += 1


threads = [threading.Thread(target=f) for f in (writer, reader) * 4]
for t in threads:
    t.start()
for t in threads:
    t.join()
print(f"writes: {a} of {4 * N}, bad reads: {bad}")
