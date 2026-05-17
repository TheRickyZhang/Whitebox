#include <bits/stdc++.h>
using namespace std;

class Connect4Bot {
  int g[7][7], h[7];
  static constexpr int ME = 1, OP = 2, INF = 1e9;
  int dr[4] = {0, 1, 1, 1};
  int dc[4] = {1, 0, 1, -1};
  int ord[7] = {3, 2, 4, 1, 5, 0, 6};

  bool in(int r, int c) {
    return r >= 0 && r < 7 && c >= 0 && c < 7;
  }

  int play(int c, int p) {
    int r = h[c]++;
    g[r][c] = p;
    return r;
  }

  void undo(int c) {
    g[--h[c]][c] = 0;
  }

  bool win(int r, int c, int p) {
    for(int k = 0; k < 4; k++) {
      int cnt = 1;
      for(int s : {-1, 1}) {
        int nr = r + dr[k] * s, nc = c + dc[k] * s;
        while(in(nr, nc) && g[nr][nc] == p) {
          cnt++;
          nr += dr[k] * s;
          nc += dc[k] * s;
        }
      }
      if(cnt >= 4) return true;
    }
    return false;
  }

  int seg(int a, int b) {
    if(a && b) return 0;
    static int w[5] = {0, 1, 6, 40, 1000000};
    return a ? w[a] : -w[b];
  }

  int rawEval() {
    int s = 0;
    for(int r = 0; r < 7; r++) s += (g[r][3] == ME) - (g[r][3] == OP);

    auto add = [&](int r, int c, int vr, int vc) {
      int a = 0, b = 0;
      for(int t = 0; t < 4; t++) {
        a += g[r + vr * t][c + vc * t] == ME;
        b += g[r + vr * t][c + vc * t] == OP;
      }
      s += seg(a, b);
    };

    for(int r = 0; r < 7; r++) for(int c = 0; c + 3 < 7; c++) add(r, c, 0, 1);
    for(int r = 0; r + 3 < 7; r++) for(int c = 0; c < 7; c++) add(r, c, 1, 0);
    for(int r = 0; r + 3 < 7; r++) for(int c = 0; c + 3 < 7; c++) add(r, c, 1, 1);
    for(int r = 3; r < 7; r++) for(int c = 0; c + 3 < 7; c++) add(r, c, -1, 1);

    return s;
  }

  int negamax(int d, int a, int b, int p) {
    if(!d) {
      int s = rawEval();
      return p == ME ? s : -s;
    }

    int best = -INF;
    bool any = false;
    for(int c : ord) if(h[c] < 7) {
      any = true;
      int r = play(c, p);
      int cur = win(r, c, p) ? INF - d : -negamax(d - 1, -b, -a, 3 - p);
      undo(c);

      best = max(best, cur);
      a = max(a, cur);
      if(a >= b) break;
    }
    return any ? best : 0;
  }

public:
  int move(Board& board) {
    memset(g, 0, sizeof(g));
    for(int c = 0; c < 7; c++) {
      h[c] = 0;
      for(int r = 0; r < 7; r++) {
        g[r][c] = board[r][c];
        if(g[r][c]) h[c] = r + 1;
      }
    }

    int best = -INF, res = 3;
    for(int c : ord) if(h[c] < 7) {
      int r = play(c, ME);
      int cur = win(r, c, ME) ? INF : -negamax(3, -INF, INF, OP);
      undo(c);
      if(cur > best) best = cur, res = c;
    }
    return res;
  }
};
