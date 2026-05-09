#include <bits/stdc++.h>
using namespace std;

class RollingCorr {
  double sum_x{}, sum_y{};
  double num{};
  double xden_sq{}, yden_sq{};
  long long n = 0;

public:
  RollingCorr() = default;

  double update(double x, double y) {
    if (n > 0) {
      double mx = sum_x / n;
      double my = sum_y / n;
      double dx = x - mx;
      double dy = y - my;
      double k = (double)n / (n + 1);
      /*
        Intuition for how variance changes with one variable:
        Let m be the old mean, dx = x - m, dm = dx / (n + 1), and m' = m + dm be the new mean
        Old points:
        for i, let deviation a_i = x_i - m. Then:
        sum (a_i - dm)^2 - sum(a_i) = -2*dm*sum(a_i) + n*dm^2
        So variance += n * dm^2 = n/(n+1)^2 * dx^2 (since sum(a_i) = 0)

        New point:
        x - m' = dx - dm = n/(n+1) * dx,
        So variance += (n/(n+1) * dx)^2.

        Adding both gives:
        (n + n^2) / (n+1)^2 * dx^2 = n/(n+1) * dx^2.

        So we apply this to each pair xx, yy, xy.
      */
      num += k * dx * dy;
      xden_sq += k * dx * dx;
      yden_sq += k * dy * dy;
    }
    n++;
    sum_x += x;
    sum_y += y;
    if (n < 2 || xden_sq <= 0 || yden_sq <= 0)
      return 0.0;
    double sign = num > 0 ? 1 : -1;
    double res = num / sqrtl(xden_sq * yden_sq);
    return sign * res;
  }
};
