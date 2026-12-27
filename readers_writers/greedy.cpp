#include <chrono>
#include <iostream>
#include <thread>
using namespace std;
using Clock = chrono::steady_clock;

void work(int ms) { this_thread::sleep_for(chrono::milliseconds(ms)); }   // simulates work

long since(Clock::time_point start) {
  return chrono::duration_cast<chrono::milliseconds>(Clock::now() - start).count();
}

int main() {
  RWLock rw;
  auto start = Clock::now();                    // a writer comes back at once, for 2 seconds
  thread writer([&] { while (since(start) < 2000) { rw.start_write(); work(50); rw.end_write(); } });
  work(20);
  auto came = Clock::now();
  rw.start_read();
  cout << "reader waited, greedy writer:  " << since(came) << " ms" << endl;
  rw.end_read();
  writer.join();

  start = Clock::now();                         // the same with a greedy reader
  thread reader([&] { while (since(start) < 2000) { rw.start_read(); work(50); rw.end_read(); } });
  work(20);
  came = Clock::now();
  rw.start_write();
  cout << "writer waited, greedy reader:  " << since(came) << " ms" << endl;
  rw.end_write();
  reader.join();
}
