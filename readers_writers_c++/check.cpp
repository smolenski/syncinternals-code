#include <atomic>
#include <iostream>
#include <mutex>
#include <shared_mutex>
#include <thread>
#include <vector>
using namespace std;

int main() {
  const int N = 20000;                          // operations per thread
  Mutex m;
  long a = 0, b = 0;                            // writers keep them equal
  atomic<long> bad(0);
  vector<thread> threads;
  for (int t = 0; t < 4; ++t) {
    threads.emplace_back([&] {
      for (int i = 0; i < N; ++i) { unique_lock lock(m); ++a; ++b; }
    });
    threads.emplace_back([&] {
      for (int i = 0; i < N; ++i) { shared_lock lock(m); if (a != b) ++bad; }
    });
  }
  for (auto & t : threads) t.join();
  cout << "writes: " << a << " of " << 4 * N << ", bad reads: " << bad << endl;
}
