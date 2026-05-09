#include <bits/stdc++.h>
using namespace std;

#define f(i, n) for(int i = 0; i < (n); i++)

void solve(int n, int k, vector<int> &a) {
  int g = gcd(n, k);
  int len = n / g;

  f(it, g) {
    int s = it;
    int i = (s - k + n) % n;
    int next = a[s];
    f(_, len) {
      int old = a[i];
      a[i] = old + next;
      next = old;
      i = (i - k + n) % n;
    }
  }
}
