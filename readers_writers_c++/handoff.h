#pragma once
#include <condition_variable>
#include <mutex>

class Mutex {
public:
  void lock_shared() {
    std::unique_lock guard(m);
    if (writing || write_ticket || (waiting_writers > 0 && read_tickets == 0)) {
      ++waiting_readers;
      while (read_tickets == 0) cond_read.wait(guard);
      --waiting_readers;
      --read_tickets;                           // I was invited
    }
    ++readers;
  }

  void unlock_shared() {
    std::lock_guard guard(m);
    --readers;
    if (readers + read_tickets == 0 && waiting_writers > 0) {
      write_ticket = true;                      // the last reader invites one writer
      cond_write.notify_one();
    }
  }

  void lock() {
    std::unique_lock guard(m);
    if (writing || write_ticket || readers + read_tickets > 0) {
      ++waiting_writers;
      do cond_write.wait(guard); while (!write_ticket);
      --waiting_writers;
      write_ticket = false;                     // I was invited
    }
    writing = true;
  }

  void unlock() {
    std::lock_guard guard(m);
    writing = false;
    if (waiting_readers > 0) {
      read_tickets = waiting_readers;           // the writer invites all waiting readers
      cond_read.notify_all();
    } else if (waiting_writers > 0) {
      write_ticket = true;                      // or one writer
      cond_write.notify_one();
    }
  }

private:
  std::mutex m;
  std::condition_variable cond_read;            // readers sleep here
  std::condition_variable cond_write;           // writers sleep here
  int readers = 0, waiting_readers = 0, waiting_writers = 0;
  int read_tickets = 0;                         // invited readers, not inside yet
  bool write_ticket = false;                    // an invited writer, not inside yet
  bool writing = false;
};
