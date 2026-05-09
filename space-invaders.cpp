class SpaceInvaders {
public:
  enum Result { RUNNING = 0, WIN = 1, LOSE = 2 };

  SpaceInvaders(vector<vector<int>> board, int lives)
      : g(std::move(board)), lives(lives) {
    H = g.size();
    W = H ? g[0].size() : 0;
    findPlayer();
  }

  vector<vector<int>> getBoard() const { return g; }
  int getLives() const { return lives; }
  bool isGameOver() const { return res != RUNNING; }
  int getResult() const { return res; }

  void moveLeft()  { movePlayer(0, -1); }
  void moveRight() { movePlayer(0, 1); }
  void moveUp()    { movePlayer(-1, 0); }
  void moveDown()  { movePlayer(1, 0); }

  void shoot() {
    if (isGameOver()) return;

    int r = pr - 1, c = pc;
    if (!inside(r, c)) return;

    int& x = g[r][c];

    if (x == EMPTY) {
      x = PLAYER_BULLET;
    } else if (x == ALIEN) {
      x = EMPTY;
    } else if (x == ALIEN_BULLET) {
      x = EMPTY;
    }
  }

  void alienShoot(int col) {
    if (isGameOver()) return;
    if (col < 0 || col >= W) return;

    int r = lowestAlien(col);
    if (r == -1) return;

    int nr = r + 1;
    if (nr >= H) return;

    int& x = g[nr][col];

    if (x == EMPTY) {
      x = ALIEN_BULLET;
    } else if (x == PLAYER) {
      hitPlayer();
    } else if (x == PLAYER_BULLET) {
      x = EMPTY;
    }
  }

  void tick() {
    if (isGameOver()) return;

    moveBullets();
    if (isGameOver()) return;

    moveAliens();
    if (isGameOver()) return;

    if (!hasAlien()) res = WIN;
  }

private:
  enum Cell {
    EMPTY = 0,
    PLAYER = 1,
    ALIEN = 2,
    PLAYER_BULLET = 3,
    ALIEN_BULLET = 4
  };

  enum Mask {
    M_PLAYER = 1 << 0,
    M_ALIEN  = 1 << 1,
    M_PB     = 1 << 2,
    M_AB     = 1 << 3
  };

  vector<vector<int>> g;
  int H = 0, W = 0;
  int lives = 0;
  int res = RUNNING;
  int dir = 1;
  int pr = -1, pc = -1;

  bool inside(int r, int c) const {
    return 0 <= r && r < H && 0 <= c && c < W;
  }

  void hitPlayer() {
    --lives;
    if (lives == 0) res = LOSE;
  }

  void findPlayer() {
    pr = pc = -1;

    for (int r = 0; r < H; ++r) {
      for (int c = 0; c < W; ++c) {
        if (g[r][c] == PLAYER) {
          pr = r;
          pc = c;
          return;
        }
      }
    }
  }

  bool hasAlien() const {
    for (auto& row : g) {
      for (int x : row) {
        if (x == ALIEN) return true;
      }
    }
    return false;
  }

  int lowestAlien(int c) const {
    for (int r = H - 1; r >= 0; --r) {
      if (g[r][c] == ALIEN) return r;
    }
    return -1;
  }

  vector<pair<int, int>> aliens() const {
    vector<pair<int, int>> a;

    for (int r = 0; r < H; ++r) {
      for (int c = 0; c < W; ++c) {
        if (g[r][c] == ALIEN) a.push_back({r, c});
      }
    }

    return a;
  }

  void movePlayer(int dr, int dc) {
    if (isGameOver()) return;

    int nr = pr + dr, nc = pc + dc;
    if (!inside(nr, nc)) return;

    int dst = g[nr][nc];

    g[pr][pc] = EMPTY;
    g[nr][nc] = PLAYER;
    pr = nr;
    pc = nc;

    if (dst == ALIEN || dst == PLAYER_BULLET || dst == ALIEN_BULLET) {
      hitPlayer();
    }
  }

  void addStatic(vector<vector<int>>& mask, int r, int c) const {
    if (g[r][c] == PLAYER) mask[r][c] |= M_PLAYER;
    else if (g[r][c] == ALIEN) mask[r][c] |= M_ALIEN;
  }

  void addMovedBullet(vector<vector<int>>& mask, int r, int c) const {
    if (g[r][c] == PLAYER_BULLET) {
      if (r > 0) mask[r - 1][c] |= M_PB;
    } else if (g[r][c] == ALIEN_BULLET) {
      if (r + 1 < H) mask[r + 1][c] |= M_AB;
    }
  }

  int resolveCell(int m, int r, int c) {
    if ((m & M_PLAYER) && (m & M_AB)) {
      hitPlayer();
      pr = r, pc = c;
      return PLAYER;
    }

    if ((m & M_PLAYER) && (m & M_PB)) {
      hitPlayer();
      pr = r, pc = c;
      return PLAYER;
    }

    if ((m & M_ALIEN) && (m & M_PB)) {
      return EMPTY;
    }

    if ((m & M_PB) && (m & M_AB)) {
      return EMPTY;
    }

    if (m & M_PLAYER) {
      pr = r, pc = c;
      return PLAYER;
    }

    if (m & M_ALIEN) return ALIEN;
    if (m & M_PB) return PLAYER_BULLET;
    if (m & M_AB) return ALIEN_BULLET;

    return EMPTY;
  }

  void moveBullets() {
    vector<vector<int>> mask(H, vector<int>(W));
    vector<vector<int>> nxt(H, vector<int>(W, EMPTY));

    for (int r = 0; r < H; ++r) {
      for (int c = 0; c < W; ++c) {
        addStatic(mask, r, c);
        addMovedBullet(mask, r, c);
      }
    }

    pr = pc = -1;

    for (int r = 0; r < H; ++r) {
      for (int c = 0; c < W; ++c) {
        nxt[r][c] = resolveCell(mask[r][c], r, c);
      }
    }

    g = std::move(nxt);
  }

  bool aliensWouldHitWall(const vector<pair<int, int>>& a) const {
    for (auto [r, c] : a) {
      int nc = c + dir;
      if (nc < 0 || nc >= W) return true;
    }
    return false;
  }

  void moveAliens() {
    auto a = aliens();
    if (a.empty()) return;

    bool blocked = aliensWouldHitWall(a);

    int dr = blocked ? 1 : 0;
    int dc = blocked ? 0 : dir;

    if (blocked) dir = -dir;

    vector<vector<int>> nxt = g;

    for (auto [r, c] : a) {
      nxt[r][c] = EMPTY;
    }

    bool lose = false;

    for (auto [r, c] : a) {
      int nr = r + dr;
      int nc = c + dc;

      // Important: alien falling below the board disappears.
      if (nr >= H) continue;

      if (nr == H - 1) lose = true;

      if (nxt[nr][nc] == PLAYER) {
        hitPlayer();
      } else if (nxt[nr][nc] == PLAYER_BULLET) {
        nxt[nr][nc] = EMPTY;
      } else {
        nxt[nr][nc] = ALIEN;
      }
    }

    g = std::move(nxt);
    findPlayer();

    if (lose || lives == 0) res = LOSE;
  }
};
