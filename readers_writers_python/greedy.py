import sys
import threading
import time

from locks import LOCKS


def guest_waits(greedy, guest):  # one greedy thread comes back at once, for 2 seconds;
    start = time.monotonic()  # how long does one guest of the other kind wait?

    def greedy_thread():
        while time.monotonic() - start < 2:
            with greedy():
                time.sleep(0.05)  # simulates work, then no break

    t = threading.Thread(target=greedy_thread)
    t.start()
    time.sleep(0.02)
    came = time.monotonic()
    with guest():
        waited = time.monotonic() - came
    t.join()
    return round(waited * 1000)


lock = LOCKS[sys.argv[1]]()
print("reader waits, greedy writer: ", guest_waits(lock.write, lock.read), "ms")
print("writer waits, greedy reader: ", guest_waits(lock.read, lock.write), "ms")
