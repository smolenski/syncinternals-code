#include <chrono>
#include <iostream>
#include <mutex>
#include <shared_mutex>
#include <thread>
#include <vector>
using namespace std;
using Clock = chrono::steady_clock;
using Reader = shared_lock<Mutex>;              // Mutex comes from the -include file
using Writer = unique_lock<Mutex>;

void work(int ms) { this_thread::sleep_for(chrono::milliseconds(ms)); }   // simulates work

long since(Clock::time_point start) {
  return chrono::duration_cast<chrono::milliseconds>(Clock::now() - start).count();
}

void only_readers() {                           // 5 readers come together
  Mutex m;
  vector<thread> readers;
  auto start = Clock::now();
  for (int i = 0; i < 5; ++i)
    readers.emplace_back([&] { Reader lock(m); work(100); });
  for (auto & t : readers) t.join();
  cout << "5 readers, 100 ms each:       " << since(start) << " ms" << endl;
}

template <class Crowd, class Guest>             // 3 threads come again and again, for 2 seconds;
long guest_waits() {                            // how long does one guest of the other kind wait?
  Mutex m;
  vector<thread> crowd;
  auto start = Clock::now();
  for (int i = 0; i < 3; ++i)
    crowd.emplace_back([&, i] {
      work(20 * i);                             // so they do not come at the same time
      while (since(start) < 2000) {
        { Crowd lock(m); work(50); }
        work(10);
      }
    });
  work(120);
  auto came = Clock::now();
  long waited;
  { Guest lock(m); waited = since(came); }
  for (auto & t : crowd) t.join();
  return waited;
}

int main() {
  only_readers();
  cout << "writer waits, busy readers:   " << guest_waits<Reader, Writer>() << " ms" << endl;
  cout << "reader waits, busy writers:   " << guest_waits<Writer, Reader>() << " ms" << endl;
}
