#include <bits/stdc++.h>
using namespace std;


#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
template<typename T> using oset = tree<T, null_type, less<>, rb_tree_tag, tree_order_statistics_node_update>;
template<typename K, typename V> using omap = tree<K, V, less<>, rb_tree_tag, tree_order_statistics_node_update>;

#define int long long
#define f(i, to) for (int i = 0; i < (to); ++i)
using vi = vector<int>;

// Assume defined
// int hash_fn(string key) {
//   return std::hash(key) % INT_MAX;
// }

// Major details:
// using strong typedefs / phantom type pattern to more explicitly document the different types of ids
// How to organize a lot of state to not get confused
// Possible use of order statistics tree to optimize best from next k entries

constexpr long long INF = LLONG_MAX;
constexpr long long RING_SZ = 1LL<<32;

// Strong typedef (phantom type) pattern: distinct types that implicitly convert to the underlying type
template<typename Tag>
struct Id {
  long long val;
  Id() = default;
  explicit Id(long long v) : val(v) {}
  operator long long() const { return val; }
  auto operator<=>(const Id&) const = default;
};

using server_id  = Id<struct server_tag>;
using chat_id    = Id<struct chat_tag>;
using virtual_id = Id<struct virtual_tag>;


// // will overflow if wrap behind
// template<typename T>
// int getNext(set<T>& s, auto val, int k = 1) {
//   int sz = s.size();
//   int pos = s.order_of_key(T(val)) + (k-1);
//   if(pos >= sz) {
//     return *s.find_by_order(pos - sz) + RING_SZ;
//   } else {
//     return *s.find_by_order(pos);
//   }
// }
//
// template<typename T, typename U>
// int getNext(map<T, U>& mp, auto val, int k = 1) {
//   int sz = mp.size();
//   int pos = mp.order_of_key(T(val)) + (k-1);
//   if(pos >= sz) {
//     return mp.find_by_order(pos - sz)->first + RING_SZ;
//   } else {
//     return mp.find_by_order(pos)->first;
//   }
// }

template<typename T, typename U>
U getNextVal(map<T, U>& mp, auto val) {
  auto it = mp.lower_bound(T(val));
  if(it == mp.end()) it = mp.begin();
  assert(it != mp.end());
  return it->second;
}


// Typical design LRU impl yada yada
struct LRU {
  int cap;
  list<long long> order; // front = most recent
  unordered_map<long long, list<long long>::iterator> pos;

  LRU() : cap(0) {}
  LRU(int c) : cap(c) {}

  bool contains(long long key) const { return pos.count(key); }
  int size() const { return pos.size(); }
  int available() const { return cap - size(); }

  void touch(long long key) {
    remove(key);
    order.push_front(key);
    pos[key] = order.begin();
  }

  void remove(long long key) {
    auto it = pos.find(key);
    if(it != pos.end()) {
      order.erase(it->second);
      pos.erase(it);
    }
  }

  long long evict_lru() {
    assert(!order.empty());
    long long victim = order.back();
    order.pop_back();
    pos.erase(victim);
    return victim;
  }
};

struct Server {
  // Not specified in probem? Herm...
  static constexpr int MAX_VRAM_CAP = 50;
  static constexpr int MAX_RAM_CAP = 50;

  LRU vram{MAX_VRAM_CAP};
  LRU ram{MAX_RAM_CAP};

  // Returns available capacity if chat is loaded in that tier, -1 otherwise
  int vram_available(chat_id c) const { return vram.contains(c) ? vram.available() : -1; }
  int ram_available(chat_id c) const { return ram.contains(c) ? ram.available() : -1; }

  void load_to_vram(chat_id c) {
    ram.remove(c);
    if(vram.contains(c)) { vram.touch(c); return; }
    if(vram.available() <= 0) {
      load_to_ram(chat_id(vram.evict_lru()));
    }
    vram.touch(c);
  }

  void load_to_ram(chat_id c) {
    if(ram.contains(c)) { ram.touch(c); return; }
    if(ram.available() <= 0) {
      ram.evict_lru();
    }
    ram.touch(c);
  }
};

class HashRing {
  map<virtual_id, server_id> ring;
  map<server_id, Server> servers;
  map<server_id, set<virtual_id>> virtualIds;
  map<server_id, set<chat_id>> serverToAffinity;

  map<string, server_id> nameToSid;
  map<server_id, string> sidToName;
  int nextSid = 0;

  server_id resolve_sid(const string& name) {
    auto it = nameToSid.find(name);
    if(it != nameToSid.end()) return it->second;
    server_id sid(nextSid++);
    nameToSid[name] = sid;
    sidToName[sid] = name;
    return sid;
  }

public:
  void add_server(const string& name) {
    server_id sid = resolve_sid(name);
    auto& vids = virtualIds[sid];
    vids.clear();
    virtual_id hashed_id(hash_fn(name));
    vids.insert(hashed_id);
    ring[hashed_id] = sid;
  }

  void add_server(const string& name, int cnt) {
    server_id sid = resolve_sid(name);
    auto& vids = virtualIds[sid];
    vids.clear();
    for(int i = 0; i < cnt; i++) {
      string key = name + "#" + to_string(i);
      virtual_id hashed_id(hash_fn(key));
      vids.insert(hashed_id);
      ring[hashed_id] = sid;
    }
  }

  void remove_server(const string& name) {
    auto it = nameToSid.find(name);
    if(it == nameToSid.end()) return;
    for(virtual_id vid : virtualIds[it->second]) {
      ring.erase(vid);
    }
  }

  string get_server(const string& chat) {
    // Hm empty ring behavior isn't defined
    if(ring.empty()) return "";
    server_id sid = getNextVal(ring, hash_fn(chat));
    return sidToName[sid];
  }

  void record_affinity(const string& server, const string& chat) {
    serverToAffinity[nameToSid[server]].insert(chat_id(hash_fn(chat)));
  }

  string get_server_v3(const string& chat, int k) {
    if(ring.empty()) return "";
    chat_id c(hash_fn(chat));
    auto it = ring.lower_bound(virtual_id(c));
    if(it == ring.end()) it = ring.begin();

    set<server_id> seen;
    int limit = ring.size();
    while((int)seen.size() < k && limit-- > 0) {
      server_id sid = it->second;
      if(seen.insert(sid).second) {
        if(serverToAffinity[sid].contains(c)) {
          return sidToName[sid];
        }
      }
      if(++it == ring.end()) it = ring.begin();
    }
    return get_server(chat);
  }

  void load_to_vram(const string& server, const string& chat) {
    servers[nameToSid[server]].load_to_vram(chat_id(hash_fn(chat)));
  }

  void load_to_ram(const string& server, const string& chat) {
    servers[nameToSid[server]].load_to_ram(chat_id(hash_fn(chat)));
  }

  string get_server_v4(const string& chat, int k) {
    if(ring.empty()) return "";

    auto it = ring.lower_bound(virtual_id(hash_fn(chat)));
    if(it == ring.end()) it = ring.begin();
    server_id primary = it->second;

    chat_id c(hash_fn(chat));
    auto& ps = servers[primary];
    if(ps.vram_available(c) >= 0) return sidToName[primary];
    if(ps.ram_available(c) >= 0) return sidToName[primary];

    server_id best_vram(-1), best_ram(-1);
    int best_vram_avail = 0, best_ram_avail = 0;

    set<server_id> seen;
    auto scan = it;
    int limit = ring.size();
    while((int)seen.size() < k && limit-- > 0) {
      server_id sid = scan->second;
      if(seen.insert(sid).second) {
        auto& srv = servers[sid];
        if(srv.vram_available(c) > best_vram_avail) {
          best_vram = sid;
          best_vram_avail = srv.vram_available(c);
        } else if(srv.ram_available(c) > best_ram_avail) {
          best_ram = sid;
          best_ram_avail = srv.ram_available(c);
        }
      }
      if(++scan == ring.end()) scan = ring.begin();
    }

    if(best_vram_avail > 0) return sidToName[best_vram];
    if(best_ram_avail > 0) return sidToName[best_ram];
    return sidToName[primary];
  }
};

int32_t main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  int n; cin >> n;
  HashRing hr;
  string op, s1, s2;
  int v;
  while(n--) {
    cin >> op;
    if(op == "ADD") {
      cin >> s1;
      if(cin >> v) hr.add_server(s1, v);
      else { cin.clear(); hr.add_server(s1); }
    } else if(op == "REMOVE") {
      cin >> s1;
      hr.remove_server(s1);
    } else if(op == "GET") {
      cin >> s1;
      cout << hr.get_server(s1) << "\n";
    } else if(op == "AFFINITY") {
      cin >> s1 >> s2;
      hr.record_affinity(s1, s2);
    } else if(op == "GET3") {
      cin >> s1 >> v;
      cout << hr.get_server_v3(s1, v) << "\n";
    } else if(op == "VRAM") {
      cin >> s1 >> s2;
      hr.load_to_vram(s1, s2);
    } else if(op == "RAM") {
      cin >> s1 >> s2;
      hr.load_to_ram(s1, s2);
    } else if(op == "GET4") {
      cin >> s1 >> v;
      cout << hr.get_server_v4(s1, v) << "\n";
    }
  }
}

