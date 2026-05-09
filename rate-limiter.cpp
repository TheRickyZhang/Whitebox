#include <bits/stdc++.h>
using namespace std;

#define int long long

using timestamp = int;
struct entry {
  int x;
  timestamp t;
};

struct RateLimiter {
  queue<entry> q;
  int curr{};
  timestamp seconds;
  int cap;
  RateLimiter(int seconds, int cap) : seconds(seconds), cap(cap) {
    cout << "null" << endl;
  }
  void add(int count, int time) {
    timestamp start_time = time - seconds;
    while(!q.empty() && q.front().t <= start_time) {
      curr -= q.front().x;
      q.pop();
    }
    count = min(count, cap - curr);
    if(count > 0) {
      q.push({count, time});
      curr += count;
    }
    cout << "null" << endl;
  } 
  void check() {
    cout << curr << endl;
  }
};

int32_t main() {
  string s;
  int seconds, cap;
  cin >> s >> seconds >> cap;
  RateLimiter rateLimiter(seconds, cap);
  while(cin >> s) {
    if(s == "add") {
      int count, time; cin >> count >> time;
      rateLimiter.add(count, time);
    } else if(s == "check") {
      rateLimiter.check();
    }
  }
}
