#include <atomic>
#include <iostream>
#include <thread>
#include <vector>
using namespace std;

int main() {
  const int N = 20000;                          // operations per thread
  RWLock rw;
  long a = 0, b = 0;                            // writers keep them equal
  atomic<long> bad(0);
  vector<thread> threads;
  for (int t = 0; t < 4; ++t) {
    threads.emplace_back([&] {
      for (int i = 0; i < N; ++i) { rw.start_write(); ++a; ++b; rw.end_write(); }
    });
    threads.emplace_back([&] {
      for (int i = 0; i < N; ++i) { rw.start_read(); if (a != b) ++bad; rw.end_read(); }
    });
  }
  for (auto & t : threads) t.join();
  cout << "writes: " << a << " of " << 4 * N << ", bad reads: " << bad << endl;
}
