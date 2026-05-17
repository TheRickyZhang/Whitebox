#include <bits/stdc++.h>
using namespace std;

struct EventReplayer {
  int buf_sz;
  vector<string> a;
  int it;
  int cnt{};
  EventReplayer(int it, int buf_sz) : it(it), buf_sz(buf_sz) {
    a.resize(100000, "");
  }
  void push(int x, const string& s) {
    if(!a[x].empty()) {
      cout << "null" << endl;
      return;
    }
    a[x] = s;
    // Need exception here since getting an in-order sequence does not increment our buffer size
    vector<string> res;
    if(it == x) {
      res.push_back(a[it]);
      it++;
    }
    else cnt++;
    if(cnt > buf_sz) {
      cout << "error" << endl;
      return;
    }
    while(!a[it].empty()) {
      res.push_back(a[it]);
      it++;
      cnt--;
    }
    if(res.empty()) {
      cout << "null";
    } else {
      for(const string& s : res) {
        cout << s << " ";
      }
    }
    cout << endl;
  } 
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
 
  string s;
  int x, y;
  cin >> s >> x >> y;
  EventReplayer e(x, y);
  string t;
  while(cin >> s >> x >> t) {
    e.push(x, t);
  }
}
