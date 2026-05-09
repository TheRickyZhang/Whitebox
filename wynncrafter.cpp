#include <bits/stdc++.h>
using namespace std;

struct tool { 
  int cost, damage;
  bool poor{};
  tool(int cost, int damage) : cost(cost), damage(damage) {
    if(cost > damage) poor = true;
  }
};

class CraftingEngine {
  int base_durability;
  vector<tool> tools;

public:
  CraftingEngine(int b) : base_durability(b) {}

  void add(int cost, int damage) {
    tools.emplace_back(cost, damage);
  }
  int countReplacements(int threshold) {
    int cnt{}, res{};
    for(tool& t : tools) {
      t.poor ? cnt++ : cnt = 0;
      if(cnt >= threshold) {
        res++;
        cnt = 0;
      }
    }
    return res;
  }
  int maximumDamage(int min_durability) {
    int n = base_durability - min_durability;
    if(n < 0) return 0;
    vector<int> dp(n+1, 0);
    for(tool& t : tools) {
      int c = t.cost, d = t.damage;
      for(int i = n; i >= c; i--) {
        dp[i] = max(dp[i], dp[i-c] + d);
      }
    }
    return *max_element(dp.begin(), dp.end());
  }
};
