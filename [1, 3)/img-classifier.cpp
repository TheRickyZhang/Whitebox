#include <bits/stdc++.h>
#include <climits>
using namespace std;

#define F_GET(_1, _2, _3, NAME, ...) NAME
#define f(...) F_GET(__VA_ARGS__, f3, f2)(__VA_ARGS__)
#define f2(i, to) for (int i = 0; i < (to); ++i)
#define f3(i, from, to) for (int i = (from); i < (to); ++i)

using vi = vector<int>;
using vvi = vector<vi>;
using vvvi = vector<vvi>;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m, k; cin >> n >> m >> k;
  vvvi a(k, vvi(n, vi(m, 0)));
  vector<string> id(k);
  f(it, k) {
    cin >> id[it];
    f(i, n) f(j, m) cin >> a[it][i][j];
  }
  int q; cin >> q;
  vvi b(n, vi(m));
  f(_, q) {
    f(i, n) f(j, m) cin >> b[i][j];
    int best = INT_MAX;
    string res;
    f(it, k) {
      int tot = 0;
      string s = id[it];
      f(i, n) f(j, m) {
        int diff = a[it][i][j] - b[i][j];
        tot += diff * diff;
      }
      if(tot < best || (tot == best && s < res)) {
        best = tot;
        res = s;
      }
    }
    cout << res << endl;
  }
}
