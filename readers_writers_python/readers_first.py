import threading
from contextlib import contextmanager


class ReadersFirst:
    def __init__(self):
        self.cond = threading.Condition()  # everybody sleeps here
        self.readers = 0
        self.writing = False

    @contextmanager
    def read(self):
        with self.cond:
            while self.writing:  # a waiting writer? we don't care
                self.cond.wait()
            self.readers += 1
        try:
            yield  # the body of "with" runs here
        finally:
            with self.cond:
                self.readers -= 1
                self.cond.notify_all()

    @contextmanager
    def write(self):
        with self.cond:
            while self.writing or self.readers > 0:
                self.cond.wait()
            self.writing = True
        try:
            yield
        finally:
            with self.cond:
                self.writing = False
                self.cond.notify_all()
