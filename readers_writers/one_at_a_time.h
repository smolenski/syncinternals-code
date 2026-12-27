#pragma once
#include <condition_variable>
#include <mutex>

class RWLock {
public:
  void start_read()  { enter(); }
  void end_read()    { leave(); }
  void start_write() { enter(); }
  void end_write()   { leave(); }

private:
  std::mutex m;
  std::condition_variable cond;
  bool busy = false;                            // is anybody inside?

  void enter() {
    std::unique_lock<std::mutex> lock(m);
    while (busy) cond.wait(lock);
    busy = true;
  }

  void leave() {
    std::lock_guard<std::mutex> lock(m);
    busy = false;
    cond.notify_one();
  }
};
