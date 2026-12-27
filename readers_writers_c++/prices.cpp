#include <iostream>
#include <map>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <thread>
using namespace std;

class Prices {
public:
  int get(const string & name) const {
    shared_lock lock(m);                        // reader: together with other readers
    auto it = prices.find(name);
    return it == prices.end() ? 0 : it->second;
  }

  void set(const string & name, int price) {
    unique_lock lock(m);                        // writer: alone
    prices[name] = price;
  }

private:
  mutable shared_mutex m;                       // mutable: get() is const, but it locks
  map<string, int> prices;
};

int main() {
  Prices p;
  p.set("tea", 3);
  thread writer([&] { p.set("coffee", 5); });
  thread reader1([&] { p.get("tea"); });
  thread reader2([&] { p.get("tea"); });
  writer.join();
  reader1.join();
  reader2.join();
  cout << "tea " << p.get("tea") << ", coffee " << p.get("coffee") << endl;
}
