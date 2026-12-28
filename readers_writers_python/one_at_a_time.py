import threading


class OneAtATime:
    """A normal lock: a reader is alone too."""

    def __init__(self):
        self.lock = threading.Lock()

    def read(self):
        return self.lock

    def write(self):
        return self.lock
