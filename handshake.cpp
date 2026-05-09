#include <bits/stdc++.h>
using namespace std;

/*
* Context:
* Our goal is to eventually get agreed state that client/server are connected
* That means managing the state for a particular message
*
* Note that src and dest here depend on if client -> server, or server -> client
* struct Message { src, dest, payload = {"SYN", "ACK", "SYN-ACK"}}
*
* void net_send(message)
* optional<message> net_recv
*
* Don't confuse the order:
* Client sends SYN -> Server reads SYN, sends SYN-ACK ->
* Client reads SYN-ACK, sends ACK -> Server reads ACK
* Note that client considers itself connected on step 3, while server considers itself connected on step 4. There can be a mismatch!
*/

// struct Message {
//   int src, dst;
//   string payload;
// };
//
// void net_send(Message message) {
//
// }
// optional<Message> net_recv() {
//   // trivial impl for local compilation
//   return nullopt;
// }

struct Client {
  int id, server_id;
  // minimal representation of our state. If we used booleans like started/connected we would have impossible combination
  enum class State {
    IDLE,
    SYN_SENT,
    CONNECTED
  };
  vector<Message> pending;
  State state = State::IDLE;
  Client(int id, int server_id) : id(id), server_id(server_id) {}
  
  // Queue here because we are only allowed to call send/recv in tick()
  // Should only effectively queue once, even if called multiple times
  void connect() {
    if(state == State::IDLE) {
      pending.emplace_back(id, server_id, "SYN");
      state = State::SYN_SENT;
    }
  }
  void tick() {
    while(optional<Message> message = net_recv()) {
      if(message->src == server_id && message->dst == id
          && message->payload == "SYN-ACK"
          && state == State::SYN_SENT) {
        pending.emplace_back(id, server_id, "ACK");
        state = State::CONNECTED;
      }
    }
    for(Message m : pending) {
      net_send(m);
    }
    pending.clear();
  }

  bool connected() {
    return state == State::CONNECTED;
  }
};

struct Server {
  int id;
  Server(int id) : id(id) {}
  // What we've received from the client.
  enum class ClientState {
    SYN,
    ACK
  };
  // Just use strings for consistency, ideally we would use enums
  map<int, ClientState> client_state;
  vector<Message> pending;
  void tick() {
    while(optional<Message> message = net_recv()) {
      auto [src, dest, payload] = *message;
      if(dest != id) continue;
      auto it = client_state.find(src);
      if(payload == "SYN" && it == client_state.end()) {
        client_state[src] = ClientState::SYN;
        pending.emplace_back(dest, src, "SYN-ACK");
      } else if(payload == "ACK" && it != client_state.end() && it->second == ClientState::SYN) {
        client_state[src] = ClientState::ACK;
      }
    }
    for(Message m : pending) {
      net_send(m);
    }
    pending.clear();
  }
  bool has_connection(int client_id) {
    auto it = client_state.find(client_id);
    return it != client_state.end() && it->second == ClientState::ACK;
  }
};
