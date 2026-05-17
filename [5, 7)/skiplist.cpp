#include <bits/stdc++.h>
using namespace std;

constexpr int B = 16;
constexpr int INF = INT_MAX;

// index-based next pointers because why not
// Note this reads less intuitively than storing pointers because of all the
// dereferencing
struct Node {
  int x{};
  Node* next[B]{};
};

struct SkipList {
  uint32_t seed;
  Node* start = new Node{INT_MIN};

  SkipList(uint32_t seed) : seed(seed) {}

  // Make sure to only process level 0 to not double free
  ~SkipList() {
    Node* it = start;
    while (it) {
      Node* nxt = it->next[0];
      delete it;
      it = nxt;
    }
  }

  int next_level() {
    seed = seed * 1103515245 + 12345;
    return min(B - 1, std::countr_one(seed));
  }

  // populates update[i] with node just before x on level i
  void search_impl(int x, Node* update[B]) {
    Node* it = start;
    for (int l = B - 1; l >= 0; --l) {
      while (it->next[l] && it->next[l]->x < x) {
        it = it->next[l];
      }
      update[l] = it;
    }
  }

  bool search(int x) {
    Node* update[B];
    search_impl(x, update);
    Node* nxt = update[0]->next[0];
    return nxt && nxt->x == x;
  }

  void insert(int x) {
    Node* update[B];
    search_impl(x, update);

    if (update[0]->next[0] && update[0]->next[0]->x == x)
      return;

    int lvl = next_level();
    Node* curr = new Node{x};

    for (int k = 0; k <= lvl; ++k) {
      curr->next[k] = update[k]->next[k];
      update[k]->next[k] = curr;
    }
  }

  void remove(int x) {
    Node* update[B];
    search_impl(x, update);

    Node* target = update[0]->next[0];
    if (!target || target->x != x)
      return;

    for (int k = 0; k < B; ++k) {
      if (update[k]->next[k] == target) {
        update[k]->next[k] = target->next[k];
      }
    }

    delete target;
  }
  void display() {
    bool printed = false;
    for (int i = B - 1; i >= 0; i--) {
      Node* it = start->next[i];
      if(!it) continue;
      cout << "Level " << i << ": ";
      while (it) {
        cout << it->x << " ";
        it = it->next[i];
      }
      cout << endl;
      printed = true;
    }
    if(!printed) cout << endl;
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  string s;
  uint32_t x;
  cin >> s >> x;
  assert(s == "SkipList");
  SkipList a(x);
  while (cin >> s) {
    if (s == "insert") {
      cin >> x;
      a.insert(x);
      cout << "null" << endl;
    } else if (s == "search") {
      cin >> x;
      cout << (a.search(x) ? "true" : "false") << endl;
    } else if (s == "remove") {
      cin >> x;
      a.remove(x);
      cout << "null" << endl;
    } else if (s == "display") {
      a.display();
    } else {
      cout << "huh" << endl;
    }
  }
  return 0;
}
