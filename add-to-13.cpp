#include <bits/stdc++.h>
using namespace std;

int main() {
  int n; cin >> n;
  for(int i = 0; i < n; i++) {
    long double x, y;
    char op;
    cin >> x >> op >> y;
    long double res;
    if(op == '+') {
      res = x+y;
    } else if(op == '-') {
      res = x-y;
    } else if(op == '*') {
      res = x * y;
    } else if(op == '/') {
      res = x / y;
    }
    // doesn't actually adjust value to integer, just prints correctly
    cout << setprecision(8) << res << endl;
  }
}
