#include <bits/stdc++.h>
using namespace std;

#define f(i, to) for (int i = 0; i < (to); ++i)
using vi = vector<int>;

long long choose5(long long x) {
  if(x < 5) return 0;
  return x * (x-1) * (x-2) * (x-3) * (x-4) / 120;
}

int main() {
  string s;
  cin >> s;
  int cnt = count_if(s.begin(), s.end(), [](char c) {
    return c == '1';
  });
  double res = static_cast<double>(choose5(cnt)) / choose5(s.size());
  cout << res << endl;
}
