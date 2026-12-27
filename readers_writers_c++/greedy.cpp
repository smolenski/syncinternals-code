#include <chrono>
#include <iostream>
#include <mutex>
#include <shared_mutex>
#include <thread>
using namespace std;
using Clock = chrono::steady_clock;
using Reader = shared_lock<Mutex>;              // Mutex comes from the -include file
using Writer = unique_lock<Mutex>;

void work(int ms) { this_thread::sleep_for(chrono::milliseconds(ms)); }   // simulates work

long since(Clock::time_point start) {
  return chrono::duration_cast<chrono::milliseconds>(Clock::now() - start).count();
}

template <class Greedy, class Guest>            // one thread comes back at once, for 2 seconds;
long guest_waits() {                            // how long does one guest of the other kind wait?
  Mutex m;
  auto start = Clock::now();
  thread greedy([&] {
    while (since(start) < 2000) { Greedy lock(m); work(50); }             // no break
  });
  work(20);
  auto came = Clock::now();
  long waited;
  { Guest lock(m); waited = since(came); }
  greedy.join();
  return waited;
}

int main() {
  cout << "reader waits, greedy writer:  " << guest_waits<Writer, Reader>() << " ms" << endl;
  cout << "writer waits, greedy reader:  " << guest_waits<Reader, Writer>() << " ms" << endl;
}
