#include <bits/stdc++.h>
using namespace std;

class RingBuffer {
  int cap;
  int head{};
  int sz{};
  string* a;
public:
  RingBuffer(int cap) : cap(cap) {
    a = new string[cap];
  }
  ~RingBuffer() {
    delete[] a;
  }
  void push(const string& s) {
    // Can just overwrite
    a[(head + sz) % cap] = std::move(s);
    if(sz == cap) head++;
    else sz++;
    cout << "null" << endl;
  }
  void snapshot() {
    for(int i = head; i < head + sz; i++) {
      cout << a[i % cap] << " ";
    }
    cout << endl;
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  string s;
  int x; string t;

  unique_ptr<RingBuffer> buf;
  while(cin >> s) {
    if(s == "RingBuffer") {
      cin >> x;
      buf = make_unique<RingBuffer>(x);
    } else if(s == "push") {
      // This is assuming non-whitespace arguments
      cin >> t;
      buf->push(t);
    } else if(s == "snapshot") {
      buf->snapshot();
    } else {
      assert(false && "huh?");
    }
  }
}
