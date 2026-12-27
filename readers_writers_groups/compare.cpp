#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>
using namespace std;
using Clock = chrono::steady_clock;

void work(int ms) { this_thread::sleep_for(chrono::milliseconds(ms)); }   // simulates work

long since(Clock::time_point start) {
  return chrono::duration_cast<chrono::milliseconds>(Clock::now() - start).count();
}

void only_readers() {                           // 5 readers, no writer
  RWLock rw;
  vector<thread> readers;
  auto start = Clock::now();
  for (int i = 0; i < 5; ++i)
    readers.emplace_back([&] { rw.start_read(); work(100); rw.end_read(); });
  for (auto & t : readers) t.join();
  cout << "5 readers, 100 ms each:   " << since(start) << " ms" << endl;
}

void busy_readers() {                           // 3 readers come again and again, for 2 seconds
  RWLock rw;
  vector<thread> readers;
  auto start = Clock::now();
  for (int i = 0; i < 3; ++i)
    readers.emplace_back([&, i] {
      work(20 * i);                             // so they do not come at the same time
      while (since(start) < 2000) { rw.start_read(); work(50); rw.end_read(); work(10); }
    });
  work(100);
  auto came = Clock::now();
  rw.start_write();
  cout << "writer waited:            " << since(came) << " ms" << endl;
  rw.end_write();
  for (auto & t : readers) t.join();
}

void waiting_group() {                          // a writer is inside; 5 readers and a writer wait
  RWLock rw;
  atomic<int> inside(0);
  vector<thread> threads;
  rw.start_write();
  for (int i = 0; i < 5; ++i)
    threads.emplace_back([&] {
      rw.start_read(); ++inside; work(100); --inside; rw.end_read();
    });
  work(50);
  threads.emplace_back([&] { rw.start_write(); work(200); rw.end_write(); });
  work(50);
  rw.end_write();                               // now they can go
  work(50);
  cout << "readers let in together:  " << inside << " of 5" << endl;
  for (auto & t : threads) t.join();
}

int main() {
  only_readers();
  busy_readers();
  waiting_group();
}
