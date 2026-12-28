import threading
import time

from one_at_a_time import OneAtATime
from tickets import Tickets


def count():  # pure Python work: it needs the GIL all the time
    n = 0
    while n < 5_000_000:
        n += 1


def five_readers(lock):
    def reader():
        with lock.read():
            count()

    start = time.monotonic()
    threads = [threading.Thread(target=reader) for _ in range(5)]
    for t in threads:
        t.start()
    for t in threads:
        t.join()
    return time.monotonic() - start


print(f"one at a time:     {five_readers(OneAtATime()):.1f} s")
print(f"readers together:  {five_readers(Tickets()):.1f} s")
