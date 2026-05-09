#include <bits/stdc++.h>
#include <random>
using namespace std;


/*
* Provided methods:
* listener() -> string
* click()
* sleep_ms(ms)
*
* 
*/

/*
* What we want to do is:
*  while program is running:
*   if macro key held:
*     click, wait random delay (but still need to check when released!)
*   else:
*     wait
*
* -> listener thread, click thread
*  listener:
*     while not stopped:
*       curr = macro_held(listener())
*       if curr != prev:
*         prev = curr
*         wake up clicker
*       sleep(1)
*
*  clicker:
*    while true:
*      wait until clicking allowed
*      click once
*      interruptable_sleep(random delay)
*      
*       
*
*/

// Provided by environment
string listener() {
  return "";
}
void sleep_ms(int ms) {
}
void click() {
}

struct Autoclicker {
  const static char KEY = 'h';

  uniform_int_distribution<int> dist;
  bool held = false;
  mutex m;
  condition_variable_any cv;

  mt19937 rng;

  // Threads should be last in member order so they are destroyed first, while other members are still active
  std::jthread listener_thread, clicker_thread;

  Autoclicker(int min_delay_ms, int max_delay_ms, int seed = 1) 
        : dist(min_delay_ms, max_delay_ms), rng(seed) {}

  ~Autoclicker() {
    stop();
  }

  bool is_macro_held(const string& s) {
    return s.size() > 0 && s.back() == KEY;  
  }

  void listener_loop(stop_token st) {
    while(!st.stop_requested()) {
      bool curr_held = is_macro_held(listener());
      bool changed = false;
      {
        lock_guard<mutex> lk(m);
        if(curr_held != held) {
          held = curr_held;
          changed = true;
        }
      }
      if(changed) cv.notify_all();
      sleep_ms(1);
    }
  }

  void clicker_loop(stop_token st) {
    auto wait_until_held = [&](){
      unique_lock<mutex> lk(m);
      cv.wait(lk, st, [&]{ return held; });
      return held && !st.stop_requested();
    };
    auto delay_until_done = [&](int delay) {
      int rem = delay;
      while(rem > 0 && !st.stop_requested()) {
        int step = min(rem, 5);
        sleep_ms(step);
        rem -= step;
        // remember we need to lock anytime something shared between threads
        {
          lock_guard<mutex> lk(m);
          if(!held) return true;
        }
      }
      return !st.stop_requested();
    };
    // this wait naming means: return false if we're still waiting, so true -> can do
    while(wait_until_held()) {
      click();
      if(!delay_until_done(dist(rng))) return;
    }
  }

  void start() {
    // need to caputre this since listener_loop is member function
    // jthread automatically provides a std::stop_token so we match
    listener_thread = jthread([this](stop_token st) {
      listener_loop(st);
    });
    clicker_thread = jthread([this](stop_token st) {
      clicker_loop(st);
    });
  }

  void stop() {
    listener_thread.request_stop();
    clicker_thread.request_stop();

    // Still need this for joinable threads, since clicker may be asleep.
    cv.notify_all();

    // Usually jthreads would join upon being destroyed, but that doesn't happen here so need to call join() manually
    if(listener_thread.joinable()) listener_thread.join();
    if(clicker_thread.joinable()) clicker_thread.join();
  }
};
