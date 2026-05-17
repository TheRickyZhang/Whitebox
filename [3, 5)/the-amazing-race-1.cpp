#include <bits/stdc++.h>
using namespace std;

#define f(i, to) for (int i = 0; i < (to); ++i)
using vi = vector<int>;

constexpr int N = 1e7;
static vi primes = [] {
  vi res;
  vector<bool> p(N + 1, true);
  p[0] = p[1] = false;
  for (int i = 2; i * i <= N; i++) {
    if (p[i]) {
      for (int j = 2 * i; j <= N; j += i) {
        p[j] = false;
      }
    }
  }
  for (int i = 2; i <= N; i++) {
    if (p[i])
      res.push_back(i);
  }
  return res;
}();

void solve(MysteriousMan& man) {
  long long res = 1;
  for (int p : primes) {
    if(res * p > N) break;
    int q = p;
    // We can also binary search but a simple search should be sufficient
    while(man.ask(q)) {
      res *= p;
      q *= p;
      if(res * p > N) break;
    }
  }
  assert(res <= N);
  man.answer(res);
}
