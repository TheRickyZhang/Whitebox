#include <bits/stdc++.h>
using namespace std;

#define f(i, n) for(int i = 0; i < (n); i++)
using vi = vector<int>;

double sq(double d) {
  return d * d;
}

int main() {
  int n, k, window;
  double alp;
  cin >> n >> k >> window >> alp;
  int m = n-k;

  vector<double> a(n);
  f(i, n) cin >> a[i]; 

  double sma{}, es = a[0];
  vector<double> x, y;
  f(i, n) {
    if(i >= k) {
      double sma_pred = sma / window;
      double es_pred = es;
      x.push_back(sma_pred);
      y.push_back(es_pred);
    }
    if(i >= window) sma -= a[i-window];
    sma += a[i];
    es = alp * a[i] + (1-alp) * es;
  }
  double sma_sq = 0, es_sq = 0;
  f(i, m) {
    sma_sq += sq(x[i] - a[k+i]);
    es_sq += sq(y[i] - a[k+i]);
  }
  cout << fixed << setprecision(4);
  cout << "SMA" << endl;
  for(double d : x) cout << d << " ";
  cout << endl;
  cout << "RMSE: " << sqrt(sma_sq / m) << endl;

  cout << "ES" << endl;
  for(double d : y) cout << d << " ";
  cout << endl;
  cout << "RMSE: " << sqrt(es_sq / m) << endl;
}
