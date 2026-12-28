import threading
from contextlib import contextmanager


class Handoff:
    def __init__(self):
        self.m = threading.Lock()
        self.cond_read = threading.Condition(self.m)  # readers sleep here
        self.cond_write = threading.Condition(self.m)  # writers sleep here
        self.readers = self.waiting_readers = self.waiting_writers = 0
        self.read_tickets = 0  # invited readers, not inside yet
        self.write_ticket = False  # an invited writer, not inside yet
        self.writing = False

    @contextmanager
    def read(self):
        with self.m:
            if self.writing or self.write_ticket or (self.waiting_writers > 0 and self.read_tickets == 0):
                self.waiting_readers += 1
                while self.read_tickets == 0:
                    self.cond_read.wait()
                self.waiting_readers -= 1
                self.read_tickets -= 1  # I was invited
            self.readers += 1
        try:
            yield  # the body of "with" runs here
        finally:
            with self.m:
                self.readers -= 1
                if self.readers + self.read_tickets == 0 and self.waiting_writers > 0:
                    self.write_ticket = True  # the last reader invites one writer
                    self.cond_write.notify()

    @contextmanager
    def write(self):
        with self.m:
            if self.writing or self.write_ticket or self.readers + self.read_tickets > 0:
                self.waiting_writers += 1
                self.cond_write.wait()  # first sleep, then look for a ticket
                while not self.write_ticket:
                    self.cond_write.wait()
                self.waiting_writers -= 1
                self.write_ticket = False  # I was invited
            self.writing = True
        try:
            yield
        finally:
            with self.m:
                self.writing = False
                if self.waiting_readers > 0:
                    self.read_tickets = self.waiting_readers  # the writer invites all waiting readers
                    self.cond_read.notify_all()
                elif self.waiting_writers > 0:
                    self.write_ticket = True  # or one writer
                    self.cond_write.notify()
