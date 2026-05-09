#include <bits/stdc++.h>
using namespace std;

#define f(i, to) for (int i = 0; i < (to); ++i)
using vi = vector<int>;
struct point {
  double x, y;
};
double dist(point p, point q) {
  int dx = q.x - p.x;
  int dy = q.y - p.y;
  return dx * dx + dy * dy;
}
double INF = numeric_limits<double>::max();

int main() {
  int n, k;
  cin >> n >> k;
  const vector<point> a = [n]{
    vector<point> res(n);
    f(i, n) cin >> res[i].x >> res[i].y;
    return res;
  }();
  vector<point> centroids(k);
  f(i, k) centroids[i] = a[i];

  // point i -> centroid j that is closest
  // can use all closest = 0 for sentinel start
  vi closest(n);
  vi newClosest(n);

  // For calculating the new centroid
  vector<double> totX(k), totY(k);
  vi cnts(k, 0);

  while(true) {
    // reset state
    newClosest.assign(n, 0);
    totX.assign(k, 0); totY.assign(k, 0);
    cnts.assign(k, 0);

    f(i, n) {
      point p = a[i];
      // which centroid is it closer to?
      double best = INF;
      int _pos = -1;
      double _dx, _dy;
      f(j, k) {
        point c = centroids[j];
        double dx = p.x - c.x, dy = p.y - c.y;
        double d = sqrt(dx * dx + dy * dy);
        if(d < best) {
          best = d;
          _pos = j; _dx = dx, _dy = dy;
        } 
      }
      assert(_pos >= 0);
      newClosest[i] = _pos;
    }
    bool done = true;
    f(i, n) {
      int pj = closest[i];
      int j = newClosest[i];
      assert(pj >= 0 && j >= 0);
      if(j != pj) done = false;
      totX[j] += a[i].x;
      totY[j] += a[i].y;
      cnts[j]++;
    }
    swap(closest, newClosest);

    if(done) break;
    f(j, k) {
      if(cnts[j] != 0) {
        centroids[j] = {totX[j] / cnts[j], totY[j] / cnts[j]};    
      } 
    }
  }
  f(i, n) {
    cout << closest[i] << endl;
  }
}
