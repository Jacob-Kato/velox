#include "order.h"
#include <iostream>
#include <list>
class Orderbook {
  std::list<order> asks;
  std::list<order> bids;

public:
  Orderbook(order &neworder) {}
  void addorder(order &neworder) {
    if (neworder.side == bid) {
      bids.push_back(neworder);
    } else {
      asks.push_back(neworder);
    }
  }

  void printbook() {
    for (const auto &ask : asks) {
      std::cout << "Asks " << ask.price;
    }
    for (const auto &bid : bids) {
      std::cout << "Bids " << bid.price;
    }
  }
};
