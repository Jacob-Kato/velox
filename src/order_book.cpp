#include "order.h"
#include <iostream>
#include <vector>

class Orderbook {
  std::vector<order> asks;
  std::vector<order> bids;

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
    for (int i = 0; i < asks.size() or i < bids.size(); i++) {

      std::cout << "Asks|bids" << asks[i].price << bids[i].price;
    }
  }
};
