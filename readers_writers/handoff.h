#pragma once
#include <condition_variable>
#include <mutex>

class RWLock {
public:
  void start_read() {
    std::unique_lock<std::mutex> lock(m);
    if (writing || write_ticket || (waiting_writers > 0 && read_tickets == 0)) {
      ++waiting_readers;
      while (read_tickets == 0) cond_read.wait(lock);
      --waiting_readers;
      --read_tickets;                           // I was invited
    }
    ++readers;
  }

  void end_read() {
    std::lock_guard<std::mutex> lock(m);
    --readers;
    if (readers + read_tickets == 0 && waiting_writers > 0) {
      write_ticket = true;                      // the last reader invites one writer
      cond_write.notify_one();
    }
  }

  void start_write() {
    std::unique_lock<std::mutex> lock(m);
    if (writing || write_ticket || readers + read_tickets > 0) {
      ++waiting_writers;
      do cond_write.wait(lock); while (!write_ticket);
      --waiting_writers;
      write_ticket = false;                     // I was invited
    }
    writing = true;
  }

  void end_write() {
    std::lock_guard<std::mutex> lock(m);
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
