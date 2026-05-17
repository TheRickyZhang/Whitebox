// Return to sender
#include <bits/stdc++.h>

struct Packet {
  std::string src, dst;
  int seq;
  std::string payload;
};

// trivial impl for local compilation
void net_send(Packet message) { }
std::optional<Packet> net_recv(std::string id) { return std::nullopt; }

using namespace std;
/*
* Compared to the simpler handshake variant that just had a single payload and SYN, SYN-ACK, ACK, here we need only two: SYN, ACK, given that the "done" condition for the receiver is just that they received all the packets of data.
*
* Note that the sender does NOT need to be resending packets; the unreliability of communication going both ways rests with sender to have fault tolerance
*
The problem may seem a bit intimidating at first glance, but it's actually quite simple. All we need to do is ensure the correctness and finish guarantee of our packet policy, since there is only a single SYN-ACK cycle required for each:
- To break up our string, we can simply greedily split it up into pieces of 1024.
- To send the number of total packets, we can simply include it in every packet, which the problem suggests as the easiest method.
- We can do a simple delimiter to encode/decode this information, as placing the number first allows us to search for the first instance of the delimiter
- The sender can maintain a timer for when each part was last sent, and do a scan for which packets to send each time
- The receiver simply needs to resend an ACK if it receives any valid packet, including duplicates.

It would be more interesting if there were stricter performance requirements
*/


constexpr int DATA_BYTE_LIMIT = 1024;
constexpr int META_BYTE_LIMIT = 76;
constexpr int BYTE_LIMIT = DATA_BYTE_LIMIT + META_BYTE_LIMIT;
constexpr int MAX_SYN_SEND_CNT = 16;
constexpr int MAX_ACK_SEND_CNT = 32;
// Always takes at least 2 ticks, and can be delayed up to 5 + 5 more, so 12 is the reasonable max. In practice, a balanced value is fastest.
constexpr int MAX_DELAY = 8;

// useful sentinels that faciliate: always send this packet, or never send this packet, when using unified: last sent logic
constexpr int NOT_SENT  = -1'000'000'000;
constexpr int RECEIVED  =  1'000'000'000;
constexpr char DELIMITER = '_'; // Note this basic logic works because we always operate on the first delimiter, and to_string does not produce _.


class Sender {
public:
  Sender(string id, string receiver_id, const string& message, int n)
    : id(id), receiver_id(receiver_id),
    n(n), n_str(to_string(n)), rem(n),
    last_sent(n, NOT_SENT), data(splitData(message, n)) {}

  Sender(string id, string receiver_id, const string& message) : Sender(id, receiver_id, message, (message.size() + DATA_BYTE_LIMIT - 1) / DATA_BYTE_LIMIT) {}
  
  void tick() {
    while(optional<Packet> packet = net_recv(id)) {
      auto [src, dest, i, payload] = *packet;
      if (i < 0 || i >= n) continue;
      if(src == receiver_id && dest == id
        && payload == "ACK"
        && last_sent[i] != RECEIVED
      ) {
        last_sent[i] = RECEIVED;
        rem--;
      }
    }
    // possible to improve this to a sliding window, so we avoid having all data in transmission at once (otherwise we could've just sent the whole string?)
    int sent = 0;
    for(int i = 0; i < n && sent < MAX_SYN_SEND_CNT; i++) {
      if(t - last_sent[i] >= MAX_DELAY) {
        sent++;
        last_sent[i] = t;
        net_send(makePacket(i));
      }
    }
    t++;
  }

  bool done() {
    return rem == 0;
  }

private:
  const string id, receiver_id;
  const int n;
  const string n_str;
  int rem;
  int t = 0;
  
  const vector<string> data;
  vector<int> last_sent;

  Packet makePacket(int i) {
    return Packet{id, receiver_id, i, data[i]};
  };

  // NRVO to assign to const variable in member initializer list
  vector<string> splitData(const string& message, int n) {
    vector<string> data;
    data.reserve(n);
    for(int i = 0; i < n; i++) {
      string s = message.substr(i * DATA_BYTE_LIMIT, DATA_BYTE_LIMIT);
      data.push_back(encodePayload(s));
    }
    return data;
  }

  string encodePayload(const string& data) {
    return n_str + DELIMITER + data;
  }
};

class Receiver {
public:
  Receiver(string id, string sender_id) : id(id), sender_id(sender_id) {}

  void tick() {
    vector<Packet> toSend;
    while(optional<Packet> packet = net_recv(id)) {
      auto [src, dest, i, payload] = *packet;
      auto [packet_n, s] = decodePayload(payload);
      if(n == N_NOT_FOUND) {
        n = rem = packet_n;
        data.assign(n, "");
      } else {
        assert(n == packet_n);
      }
      if(src == sender_id && dest == id && toSend.size() < MAX_ACK_SEND_CNT) {
        if(data[i].empty()) {
          data[i] = s;
          rem--;
        }
        toSend.emplace_back(dest, src, i, "ACK");
      }
    }
    for(Packet p : toSend) {
      net_send(p);
    }
    t++;
  }
  string result() {
    if(rem > 0) return "";
    if(res == "") {
      for(string s : data) res += s;
    }
    return res;
  }

private:
  static constexpr int N_NOT_FOUND = -1;
  const string id, sender_id;

  int n = -1, rem = -1;
  int t = 0;
  vector<string> data;
  string res;
  
  pair<int, string> decodePayload(const string& s) {
    int i = s.find(DELIMITER);
    assert(i != string::npos);
    return make_pair(stoi(s.substr(0, i)), s.substr(i+1));
  }
};
