#include <bits/stdc++.h>
using namespace std;

struct box {
  virtual int foo() {
    return 0;
  }
};

struct whitebox : box {
  int foo() override {
    return 1;
  }
  int foo(int x) {
    return x+1;
  }
};
