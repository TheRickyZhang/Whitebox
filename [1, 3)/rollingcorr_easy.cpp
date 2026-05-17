#include <bits/stdc++.h>
using namespace std;

using ld = long double;
class RollingCorr {
  ld sum_x{};
  ld sum_y{};
  ld sum_xx{};
  ld sum_yy{};
  ld sum_xy{};
  int n{};

public: 
  RollingCorr() = default;
  double update(ld x, ld y) {
    n++;
    sum_x += x;
    sum_y += y;
    sum_xx += x * x;
    sum_yy += y * y;
    sum_xy += x * y;
    int nn = n * n;
    ld xx = sum_x * sum_x;
    ld yy = sum_y * sum_y;
    ld xy = sum_x * sum_y;
    // make sure to handle expansion correctly - intuitively, the middle/last terms are the "same" amortized over elements
    ld numerator = sum_xy - xy/n; 
    ld xdenom_squared = sum_xx - xx/n;
    ld ydenom_squared = sum_yy - yy/n;
    if(n < 2 || xdenom_squared * ydenom_squared == 0) return 0.0;
    int sign = numerator > 0 ? 1 : -1;
    // prefer a single sqrt function at the end instead of two for denom terms
    return sign * sqrt(numerator * numerator / (xdenom_squared * ydenom_squared));
  }
};
