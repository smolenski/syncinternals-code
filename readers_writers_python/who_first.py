import sys
import threading
import time

from locks import LOCKS


def work(ms):
    time.sleep(ms / 1000)  # simulates waiting for a disk or a network


def ms_since(start):
    return round((time.monotonic() - start) * 1000)


def only_readers(lock):  # 5 readers come together
    def reader():
        with lock.read():
            work(100)

    start = time.monotonic()
    threads = [threading.Thread(target=reader) for _ in range(5)]
    for t in threads:
        t.start()
    for t in threads:
        t.join()
    return ms_since(start)


def guest_waits(crowd, guest):  # 3 threads come again and again, for 2 seconds;
    start = time.monotonic()  # how long does one guest of the other kind wait?

    def visitor(i):
        work(20 * i)  # so they do not come at the same time
        while ms_since(start) < 2000:
            with crowd():
                work(50)
            work(10)

    threads = [threading.Thread(target=visitor, args=(i,)) for i in range(3)]
    for t in threads:
        t.start()
    work(120)
    came = time.monotonic()
    with guest():
        waited = ms_since(came)
    for t in threads:
        t.join()
    return waited


lock = LOCKS[sys.argv[1]]()
print("5 readers, 100 ms each:      ", only_readers(lock), "ms")
print("writer waits, busy readers:  ", guest_waits(lock.read, lock.write), "ms")
print("reader waits, busy writers:  ", guest_waits(lock.write, lock.read), "ms")
