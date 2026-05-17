#include <bits/stdc++.h>
using namespace std;

// Intuitive view: 
// Producer API is: log("A"), log("B"), ... stop()
// Consumer API is: run(), which interally will look at the log.
// But these are in the same class - we can assume that the correct thread will call


// for judging purposes
// namespace judge {
//   void write(const char* msg, int len);
// }


struct Logger2T {
  const int max_buffer_bytes;
  int curr_bytes = 0;
  // Note we use string here instead of a const char* + len representation, since we want an "owning" byte array
  deque<string> q;

  bool stopped = false;
  mutex m;
  condition_variable not_full, not_empty;

	Logger2T(int max_buffer_bytes) : max_buffer_bytes(max_buffer_bytes) {}

  void log(const char* msg, int len) {
    {
      unique_lock<mutex> lock(m);
      not_full.wait(lock, [&]{
        return stopped || curr_bytes + len <= max_buffer_bytes;
      });
      if(stopped) return;
      q.push_back(string(msg, len));
      curr_bytes += len;
    }
    // It is important that the consumer knows when resources are available
    not_empty.notify_one();
  }

  void stop() {
    {
      lock_guard<mutex> lock(m);
      stopped = true;
    }
    // want to notify all in shutdown to be safe in case of multiple threads
    not_empty.notify_all();
    not_full.notify_all();
  }

  // Note that this is a forever-running function until we are stopped an the queue is empty, so we use a while(true):
  void run() {
    while(true) {
      string s;
      {
        unique_lock<mutex> lock(m);
        not_empty.wait(lock, [&]{
          return !q.empty() || stopped;
        });
        if(stopped && q.empty()) break;

        // In real systems, we should make an informed tradeoff for how many items to process per lock:
        // Processing a single item per lock minimizes producer delay and log -> write latency
        // Processing many items per lock to batch write later is better for throughput
        // Best compromise is something like a batch limit (like sqrt(n))
        //
        // But here, we do single because our semantics require that we only update curr_bytes on write
        s = std::move(q.front());
        q.pop_front();
      }
      judge::write(s.data(), s.size());
      {
        lock_guard<mutex> lock(m);
        curr_bytes -= s.size();
      }
      not_full.notify_one(); // we would prefer notify_all() if we drained multiple items
    }
  }
};
