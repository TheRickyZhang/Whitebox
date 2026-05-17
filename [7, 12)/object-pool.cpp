#include <bits/stdc++.h>
/*
This mostly tests our understanding of raw memory semantics. We need to figure out the following:
- Our freelist data structure design: A simple way is to have a stack of free indices, and a boolean vector of which indices are used. Then our acquire checks free.empty() / free.back() and pops back / marks used[i] as true, and release checks used[i], and pushes back / marks used[i] as false, both of which take O(1).
- As specified, we want to store raw storage like byte* instead of T[] or T*, and use placement new/delete and construct_at/destroy_at (recommended) correspondingly. We should pay attention what locations need byte*, and what need T*.
- Align requirements are straightforward if you know the syntax. In release(), using uintptr_t with reinterpret_cast is a canonical way to do the checks.
- I don't have a total grasp of std::launder, but I think this solution could still be safe without using it. If you know, leave a comment.
*/

using namespace std;

template <class T>
requires is_nothrow_destructible_v<T>
class ObjectPool {
public:
  explicit ObjectPool(size_t capacity) : cap(capacity), used(cap, false) {
    free.reserve(cap);
    for(size_t i = 0; i < cap; i++) {
      free.push_back(i);
    }
    buf = static_cast<byte*>(::operator new(cap * sizeof(T), align_val_t{alignof(T)}));
  }

  ~ObjectPool() {
    for(size_t i = 0; i < cap; i++) {
      if(used[i]) {
        destroy_at(get_typed(i));
      }
    }
    ::operator delete(buf, align_val_t{alignof(T)});
  }

  ObjectPool(const ObjectPool&) = delete;
  ObjectPool& operator=(const ObjectPool&) = delete;

  template <class... Args> T* acquire(Args&&... args) {
    if(free.empty()) return nullptr;
    size_t i = free.back();
    T* res = construct_at(get_typed(i), std::forward<Args>(args)...);
    free.pop_back();
    used[i] = true;
    return res;
  }

  bool release(T* ptr) noexcept {
    if(!ptr) return false;
    // Perform pointer address checks carefully!
    uintptr_t buf_begin = reinterpret_cast<uintptr_t>(buf); 
    uintptr_t buf_end = reinterpret_cast<uintptr_t>(get(cap)); 
    uintptr_t p = reinterpret_cast<uintptr_t>(ptr);
    if(p < buf_begin || p >= buf_end || (p - buf_begin) % sizeof(T) != 0) {
      return false;
    }
    size_t i = (p - buf_begin) / sizeof(T);
    if(!used[i]) {
      return false;
    }
    destroy_at(ptr);
    used[i] = false;
    free.push_back(i);
    return true;
  }

  size_t capacity() const noexcept {
    return cap;
  }
  size_t in_use() const noexcept {
    return cap - free.size();
  }
  size_t available() const noexcept {
    return free.size();
  }

private:
  byte* buf;
  size_t cap;
  vector<char> used;
  vector<size_t> free;
  byte* get(size_t i) {
    return buf + i * sizeof(T);
  }
  // Note we don't strictly need launder based on our usages of byte* <-> T*
  T* get_typed(size_t i) {
    return reinterpret_cast<T*>(get(i));
  }
};

// int main() {
//   ObjectPool<int> pool(100);
//   int* p = pool.acquire(4);
//   bool deleted = pool.release(p);
// }
