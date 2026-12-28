import threading
from contextlib import contextmanager


class Tickets:
    def __init__(self):
        self.m = threading.Lock()
        self.cond_read = threading.Condition(self.m)  # readers sleep here
        self.cond_write = threading.Condition(self.m)  # writers sleep here
        self.readers = self.waiting_readers = self.waiting_writers = 0
        self.tickets = 0  # invited readers, not inside yet
        self.writing = False

    def may_read(self):  # the rule for a reader without a ticket
        return not self.writing and (self.readers + self.tickets == 0 or self.waiting_writers == 0)

    @contextmanager
    def read(self):
        with self.m:
            self.waiting_readers += 1
            while self.tickets == 0 and not self.may_read():
                self.cond_read.wait()
            self.waiting_readers -= 1
            self.readers += 1
            if self.tickets > 0:
                self.tickets -= 1  # I was invited
            elif self.waiting_readers > 0:
                self.tickets = self.waiting_readers  # I am the first: invite the others
                self.cond_read.notify_all()
        try:
            yield  # the body of "with" runs here
        finally:
            with self.m:
                self.readers -= 1
                if self.readers + self.tickets == 0:
                    self.cond_write.notify()

    @contextmanager
    def write(self):
        with self.m:
            self.waiting_writers += 1
            while self.writing or self.readers + self.tickets > 0:
                self.cond_write.wait()
            self.waiting_writers -= 1
            self.writing = True
        try:
            yield
        finally:
            with self.m:
                self.writing = False
                if self.waiting_readers > 0:
                    self.cond_read.notify()
                else:
                    self.cond_write.notify()
