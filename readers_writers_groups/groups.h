#pragma once
#include <condition_variable>
#include <mutex>

class RWLock {
public:
  void start_read() {
    std::unique_lock<std::mutex> lock(m);
    ++waiting_readers;
    while (tickets == 0 && !empty()) pre_wait.wait(lock);
    --waiting_readers;
    ++readers;
    if (tickets > 0) {
      --tickets;                                // I was invited
    } else if (waiting_readers > 0) {
      tickets = waiting_readers;                // I am the first: invite the others
      pre_wait.notify_all();                    // wakes the writers too
    }
  }

  void end_read() {
    std::lock_guard<std::mutex> lock(m);
    --readers;
    if (empty()) pre_wait.notify_one();
  }

  void start_write() {
    std::unique_lock<std::mutex> lock(m);
    while (!empty()) pre_wait.wait(lock);
    writing = true;
  }

  void end_write() {
    std::lock_guard<std::mutex> lock(m);
    writing = false;
    pre_wait.notify_one();
  }

private:
  bool empty() {                                // nobody inside, nobody invited
    return !writing && readers + tickets == 0;
  }

  std::mutex m;
  std::condition_variable pre_wait;             // everybody sleeps here
  int readers = 0, waiting_readers = 0;
  int tickets = 0;                              // invited readers, not inside yet
  bool writing = false;
};
