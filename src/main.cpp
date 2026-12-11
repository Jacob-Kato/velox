
#include <deque>
#include <functional>
#include <map>
#include <vector>
enum class Side { Buy, Sell };

struct Order {
  int id;
  Side side;
  int price;
  int quantity;
};

struct Trade {
  int buyId;
  int sellId;
  int price;
  int quantity;
};

class MatchingEngine {
  std::map<int, std::deque<Order>> asks;
  std::map<int, std::deque<Order>, std::greater<int>> bids;
  std::vector<Trade> trades;

public:
  MatchingEngine() {}
  void buyorder(Order &incoming) {

    while (incoming.quantity > 0 && !asks.empty()) {
      auto it = asks.begin();
      if (incoming.price < it->first)
        break;

      Order &resting = it->second.front();

      int traded = std::min(incoming.quantity, resting.quantity);

      trades.push_back({incoming.id, resting.id, resting.price, traded});
      incoming.quantity -= traded;
      resting.quantity -= traded;

      if (resting.quantity == 0)
        it->second.pop_front();

      if (it->second.empty())
        asks.erase(it);
    }

    if (incoming.quantity > 0)
      bids[incoming.price].push_back(incoming);
  }

  void sellorder(Order &incoming) {
    while (incoming.quantity > 0 && !bids.empty()) {
      auto it = bids.begin();
      if (incoming.price > it->first)
        break;

      Order &resting = it->second.back();

      int traded = std::min(incoming.quantity, resting.quantity);

      trades.push_back({incoming.id, resting.id, resting.price, traded});

      incoming.quantity -= traded;
      resting.quantity -= traded;

      if (resting.quantity == 0)
        it->second.pop_back();

      if (it->second.empty())
        asks.erase(it);
    }
    if (incoming.quantity > 0)
      asks[incoming.price].push_front(incoming);
  }

  bool remove_order(const int &Id) {
    for (auto level = bids.begin(); level != bids.end(); ++level) {
      auto &orders = level->second;
      for (auto it = orders.begin(); it != orders.end(); ++it) {
        if (it->id == Id) {
          orders.erase(it);
          if (orders.empty())
            bids.erase(level);
          return true;
        }
      }
    }

    for (auto level = asks.begin(); level != asks.end(); ++level) {
      auto &orders = level->second;
      for (auto it = orders.begin(); it != orders.end(); ++it) {
        if (it->id == Id) {
          orders.erase(it);
          if (orders.empty())
            asks.erase(level);
          return true;
        }
      }
    }

    return false;
  }
};
