#include <bits/stdc++.h>
using namespace std;

using grid = vector<vector<int>>;

int clamp255(int x) {
  return max(0, min(255, x));
}

grid brightness(grid a, int d) {
  int n = a.size(), m = a[0].size();
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      a[i][j] = clamp255(a[i][j] + d);
    }
  }
  return a;
}

grid flip_h(grid a) {
  int n = a.size(), m = a[0].size();
  for (int i = 0; i < n; ++i) {
    reverse(a[i].begin(), a[i].end());
  }
  return a;
}

grid flip_v(grid a) {
  reverse(a.begin(), a.end());
  return a;
}

grid crop(const grid& a, int r, int c, int h, int w) {
  grid b(h, vector<int>(w));
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      b[i][j] = a[r + i][c + j];
    }
  }
  return b;
}

grid rotate_90(const grid& a) {
  int n = a.size(), m = a[0].size();
  grid b(m, vector<int>(n));
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      b[j][n - 1 - i] = a[i][j];
    }
  }
  return b;
}

grid threshold(grid a, int t) {
  int n = a.size(), m = a[0].size();
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      a[i][j] = (a[i][j] >= t ? 255 : 0);
    }
  }
  return a;
}

void print(const grid& a) {
  int n = a.size(), m = a[0].size();
  cout << n << ' ' << m << '\n';
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      if (j) cout << ' ';
      cout << a[i][j];
    }
    cout << '\n';
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int N;
  cin >> N;
  vector<grid> imgs(N);

  for (int it = 0; it < N; ++it) {
    int H, W;
    cin >> H >> W;
    imgs[it].assign(H, vector<int>(W));
    for (int i = 0; i < H; ++i) {
      for (int j = 0; j < W; ++j) {
        cin >> imgs[it][i][j];
      }
    }
  }

  int S;
  cin >> S;
  for (int s = 0; s < S; ++s) {
    int img_index, K;
    cin >> img_index >> K;

    grid cur = imgs[img_index];

    for (int k = 0; k < K; ++k) {
      string op;
      cin >> op;

      if (op == "BRIGHTNESS") {
        int d;
        cin >> d;
        cur = brightness(cur, d);
      } else if (op == "FLIP_H") {
        cur = flip_h(cur);
      } else if (op == "FLIP_V") {
        cur = flip_v(cur);
      } else if (op == "CROP") {
        int r, c, h, w;
        cin >> r >> c >> h >> w;
        cur = crop(cur, r, c, h, w);
      } else if (op == "ROTATE_90") {
        cur = rotate_90(cur);
      } else if (op == "THRESHOLD") {
        int t;
        cin >> t;
        cur = threshold(cur, t);
      }
    }

    print(cur);
    if (s + 1 < S) cout << '\n';
  }

  return 0;
}
