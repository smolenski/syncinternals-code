import threading

from handoff import Handoff


class Prices:
    def __init__(self):
        self.lock = Handoff()
        self.prices = {}

    def get(self, name):
        with self.lock.read():  # reader: together with other readers
            return self.prices.get(name, 0)

    def set(self, name, price):
        with self.lock.write():  # writer: alone
            self.prices[name] = price


p = Prices()
p.set("tea", 3)
threads = [
    threading.Thread(target=p.set, args=("coffee", 5)),
    threading.Thread(target=p.get, args=("tea",)),
    threading.Thread(target=p.get, args=("tea",)),
]
for t in threads:
    t.start()
for t in threads:
    t.join()
print(f"tea {p.get('tea')}, coffee {p.get('coffee')}")
