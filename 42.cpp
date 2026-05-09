// Background: try to get the dereferencing of a pointer x to be 42 after
// passing it to foo in a certain way Know your lifetimes and how const
// interacts with pointers! const always acts to what is on its left. We can use
// a pointer to pointer here by

void foo(int const** x) {
  // While we can't reassign the value, we can reassign the pointer itself.
  static int temp = 42;
  *x = &temp;
}

/* You must define this macro, given we call it with a int const* */
#define USER_CALL(x) foo(&x)
