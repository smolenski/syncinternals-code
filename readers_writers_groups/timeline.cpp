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

void enter_times() {                            // 5 readers come together: when does each one go in?
  RWLock rw;
  vector<thread> readers;
  long entered[5];
  auto start = Clock::now();
  for (int i = 0; i < 5; ++i)
    readers.emplace_back([&, i] {
      rw.start_read();
      entered[i] = since(start);
      work(100);
      rw.end_read();
    });
  for (auto & t : readers) t.join();
  cout << "readers went in at:";
  for (long ms : entered) cout << " " << ms;
  cout << " ms" << endl;
}

void late_reader() {                            // one reader is inside, another one comes 20 ms later
  RWLock rw;
  long waited;
  thread first([&] { rw.start_read(); work(100); rw.end_read(); });
  work(20);
  thread late([&] {
    auto came = Clock::now();
    rw.start_read();
    waited = since(came);
    rw.end_read();
  });
  first.join();
  late.join();
  cout << "late reader waited: " << waited << " ms" << endl;
}

void count_reads() {                            // 3 readers come again and again, no writer
  RWLock rw;
  atomic<int> reads(0);
  vector<thread> readers;
  auto start = Clock::now();
  for (int i = 0; i < 3; ++i)
    readers.emplace_back([&, i] {
      work(20 * i);                             // so they do not come at the same time
      while (since(start) < 2000) { rw.start_read(); work(50); rw.end_read(); ++reads; work(10); }
    });
  for (auto & t : readers) t.join();
  cout << "reads in 2 seconds: " << reads << endl;
}

int main() {
  enter_times();
  late_reader();
  count_reads();
}
