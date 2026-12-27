#pragma once
#include <condition_variable>
#include <mutex>

class RWLock {
public:
  void start_read() {
    std::unique_lock<std::mutex> lock(m);
    ++waiting_readers;
    while (writing || (readers > 0 && waiting_writers > 0)) cond_read.wait(lock);
    --waiting_readers;
    ++readers;
  }

  void end_read() {
    std::lock_guard<std::mutex> lock(m);
    --readers;
    if (readers == 0) cond_write.notify_one();
  }

  void start_write() {
    std::unique_lock<std::mutex> lock(m);
    ++waiting_writers;
    while (writing || readers > 0) cond_write.wait(lock);
    --waiting_writers;
    writing = true;
  }

  void end_write() {
    std::lock_guard<std::mutex> lock(m);
    writing = false;
    if (waiting_readers > 0) cond_read.notify_all();
    else cond_write.notify_one();
  }

private:
  std::mutex m;
  std::condition_variable cond_read;            // readers sleep here
  std::condition_variable cond_write;           // writers sleep here
  int readers = 0, waiting_readers = 0, waiting_writers = 0;
  bool writing = false;
};
