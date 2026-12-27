#pragma once
#include <condition_variable>
#include <mutex>

class RWLock {
public:
  void start_read() {
    std::unique_lock<std::mutex> lock(m);
    while (writing) cond.wait(lock);            // other readers are no problem
    ++readers;
  }

  void end_read() {
    std::lock_guard<std::mutex> lock(m);
    --readers;
    cond.notify_all();
  }

  void start_write() {
    std::unique_lock<std::mutex> lock(m);
    while (writing || readers > 0) cond.wait(lock);
    writing = true;
  }

  void end_write() {
    std::lock_guard<std::mutex> lock(m);
    writing = false;
    cond.notify_all();
  }

private:
  std::mutex m;
  std::condition_variable cond;
  int readers = 0;                              // readers inside
  bool writing = false;                         // is a writer inside?
};
