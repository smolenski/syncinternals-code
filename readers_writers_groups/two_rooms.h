#pragma once
#include <condition_variable>
#include <mutex>

class RWLock {
public:
  void start_read() {
    std::unique_lock<std::mutex> lock(m);
    ++waiting_readers;
    while (tickets == 0 && !may_read()) cond_read.wait(lock);
    --waiting_readers;
    ++readers;
    if (tickets > 0) {
      --tickets;                                // I was invited
    } else if (waiting_readers > 0) {
      tickets = waiting_readers;                // I am the first: invite the others
      cond_read.notify_all();
    }
  }

  void end_read() {
    std::lock_guard<std::mutex> lock(m);
    --readers;
    if (readers + tickets == 0) cond_write.notify_one();
  }

  void start_write() {
    std::unique_lock<std::mutex> lock(m);
    ++waiting_writers;
    while (writing || readers + tickets > 0) cond_write.wait(lock);
    --waiting_writers;
    writing = true;
  }

  void end_write() {
    std::lock_guard<std::mutex> lock(m);
    writing = false;
    if (waiting_readers > 0) cond_read.notify_one();
    else cond_write.notify_one();
  }

private:
  bool may_read() {                             // the rule for a reader without a ticket
    return !writing && (readers + tickets == 0 || waiting_writers == 0);
  }

  std::mutex m;
  std::condition_variable cond_read;            // readers sleep here
  std::condition_variable cond_write;           // writers sleep here
  int readers = 0, waiting_readers = 0, waiting_writers = 0;
  int tickets = 0;                              // invited readers, not inside yet
  bool writing = false;
};
