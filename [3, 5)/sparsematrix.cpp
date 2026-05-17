#include <bits/stdc++.h>
using namespace std;

#define f(i, to) for (int i = 0; i < (to); ++i)
using vi = vector<int>;

class SparseMatrix {
  int n, m, cnt{};
  map<int, map<int, int>> mat;
  using MAT = map<int, map<int, int>>;
  using RIT = MAT::iterator;
  using CIT = map<int, int>::iterator;

  void add(int i, int j, int x) {
    auto [rit, _] = mat.try_emplace(i);
    auto& row = rit->second;
    auto [cit, inserted] = row.try_emplace(j, 0);
    add(rit, cit, x, inserted);
  }

  // Add operations do NOT clean empty rows at the end because that might be inefficient in batch operations.
  void add(RIT& rit, CIT& cit, int x, bool inserted) {
    assert(x != 0); // Implicitly tied to requirement that no 0 values are stored in mat
    if(!inserted) cnt--;
    cit->second += x;
    if(cit->second != 0) cnt++;
    else {
      auto& row = rit->second;
      row.erase(cit);
      // Empty rows are not cleaned here:
      // if(row.empty()) mat.erase(rit);
    }
  }
public:
  // Want definition for using operator[] but shouldn't ever need to default construct
  // (it is implied by the problem that references to matrix names are always valid)
  SparseMatrix() : n(0), m(0) {
    // assert(false);
  }
  SparseMatrix(int n, int m) : n(n), m(m), cnt(0) {}

  int get(int i, int j) {
    if(auto rit = mat.find(i); rit != mat.end()) {
      if(auto cit = rit->second.find(j); cit != rit->second.end()) { 
        return cit->second;
      }
    }
    return 0;
  }

  void set(int i, int j, int x) {
    // x == 0 needs to be handled separately, since we can optimize with additional earlier returns
    if(x == 0) {
      auto rit = mat.find(i);
      if(rit == mat.end()) {
        return;
      }
      auto& row = rit->second;
      auto cit = row.find(j);
      if(cit == row.end()){
        return;
      }
      row.erase(cit);
      cnt--;
      if(row.empty()) mat.erase(rit);
      return;
    }
    auto& row = mat[i];
    auto [_, added] = row.insert_or_assign(j, x);
    if(added) cnt++;
  }

  int nnz() {
    return cnt;
  }

  bool canAdd(const SparseMatrix& other) const {
    return n == other.n && m == other.m;
  }
  bool canMultiply(const SparseMatrix& other) const {
    return m == other.n;
  }

  // Need to be careful to maintain cnt in our operator overloads

  SparseMatrix& operator+=(const SparseMatrix& other) {
    assert(this->canAdd(other));
    for(const auto& [i, o_row] : other.mat) {
      auto [rit, _] = mat.try_emplace(i);
      auto& row = rit->second;
      for(const auto& [j, x] : o_row) {
        auto [cit, inserted] = row.emplace(j, 0);
        add(rit, cit, x, inserted);
      }
      if(row.empty()) mat.erase(rit);
    }
    return *this;
  }

  SparseMatrix& operator*=(const SparseMatrix& other) {
    *this = *this * other;
    return *this;
  }

  friend SparseMatrix operator+(SparseMatrix a, const SparseMatrix& b) {
    a += b;
    return a;
  }

  // Natural form of * is binary operation instead of assignment
  friend SparseMatrix operator*(const SparseMatrix& a, const SparseMatrix& b) {
    assert(a.canMultiply(b));
    SparseMatrix res(a.n, b.m);
    auto& mat = res.mat;
    for(const auto& [i, a_row] : a.mat) {
      auto [rit, _] = mat.try_emplace(i);
      auto& row = rit->second;
      for(const auto& [k, x] : a_row) {
        auto o_rit = b.mat.find(k);
        if(o_rit != b.mat.end()) {
          for(const auto& [j, y] : o_rit->second) {
            auto [cit, inserted] = row.emplace(j, 0);
            res.add(rit, cit, x * y, inserted); 
          }
        }
      }
      if(row.empty()) mat.erase(rit);
    }
    return res;
  }
};


int main() {
  int k; cin >> k;
  string s, name;
  map<string, SparseMatrix> mp;

  // Good review for the different ways to insert into a map under various conditions
  // [], emplace, try_emplace, insert_or_assign
  // emplace and try_emplace are basicainty the same, except emplace wiint construct the object before checking if the key exists. So try_emplace is never better when you want to construct from params.
  // [] notably returns a REFERENCE, which is why it invokes T() when a value doesn't exist. So, if we want to populate a map value and don't need a reference, we should never be using []. (if we need more than a reference, like the iterator, use emplace)
  // f(_, k)
  f(_, k) {
    cin >> s >> name;
    if(s == "NEW") {
      int n, m;
      cin >> n >> m;
      mp.insert_or_assign(name, SparseMatrix(n, m));
    } else if(s == "SET") {
      int i, j, x;
      cin >> i >> j >> x;
      mp[name].set(i, j, x);
    } else if(s == "GET") {
      int i, j;
      cin >> i >> j;
      cout << mp[name].get(i, j) << endl;
    } else if(s == "NNZ") {
      cout << mp[name].nnz() << endl;
    } else {
      string a, b; cin >> a >> b;
      auto lit = mp.find(a), rit = mp.find(b);
      if(lit == mp.end() || rit == mp.end()) {
        cout << "ERROR" << endl;
      } else {
        if(s == "ADD") {
          if(!lit->second.canAdd(rit->second)) {
            cout << "ERROR" << endl;
          } else {
            mp.insert_or_assign(name, lit->second + rit->second);
          }
        }
        else if(s == "MUL") {
          if(!lit->second.canMultiply(rit->second)) {
            cout << "ERROR" << endl;
          } else {
            mp.insert_or_assign(name, lit->second * rit->second);
          }
        }
      }
    }
  }
}

