#include <cassert>
#include <cstdint>
#include <functional>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <deque>

enum class Side { Bid, Ask };

struct Order {
  int id;
  int price;
  int quantity;
  Side side;
};

using PriceLevel = std::deque<Order>;
using BidBook = std::map<int, PriceLevel, std::greater<int>>;
using AskBook = std::map<int, PriceLevel, std::less<int>>;

class OrderBook {
private:
  BidBook bids;
  AskBook ask;

public:
  OrderBook() = default;

  // Marked const: does not modify OrderBook state
  bool isValid(const Order &order) const {
    if( order.id > 0 &&
           order.price > 0 &&
           order.quantity > 0 &&
           (order.side == Side::Bid || order.side == Side::Ask)){return true;}
    else{return false;}
  }
  
  bool isValidBook() const {
    for (const auto& [price, level] : bids) {
        if (level.empty()) {
            return false;
        }
        for (const auto& order : level) {
            if (!isValid(order) || order.price != price) {
                return false;
            }
        }
    }

    for (const auto& [price, level] : ask) {
        if (level.empty()) {
            return false;
        }
        for (const auto& order : level) {
            if (!isValid(order) || order.price != price) {
                return false;
            }
        }
    }

    // Ensure the book is not crossed 
    if (!bids.empty() && !ask.empty()) {
        if (bids.begin()->first >= ask.begin()->first) {
            return false;
        }
    }

    return true;
}

  bool executeOrder(Order &order, int amount) const {
    if (isValid(order) && amount > 0 && amount <= order.quantity) {
      order.quantity -= amount;
      return true;
    }
    return false;
  }

  // Insert resting order
  bool insertOrder(const Order &order) {
    if (!isValid(order)) {
      return false;
    }
    if (order.side == Side::Bid) {
      bids[order.price].push_back(order);
    } else {
      ask[order.price].push_back(order);
    }
    return true;
  }

  // Marked const
  int getBestbid() const {
    if (bids.empty()) {
      return -1;
    }
    return bids.begin()->first;
  }

  // Marked const
  int getBestask() const {
    if (ask.empty()) {
      return -1;
    }
    return ask.begin()->first;
  }

  // Unambiguous spread retrieval using std::optional<int> and marked const
  // Distinguishes an empty side (std::nullopt) from a negative/crossed spread (-1)
  std::optional<int> getSpread() const {
    if (bids.empty() || ask.empty()) {
      return std::nullopt;
    }
    return ask.begin()->first - bids.begin()->first;
  }

  // Uses int64_t to prevent overflow on large aggregate quantities, and marked const
  std::int64_t getQuantity(int level, Side side) const {
    if (side == Side::Bid) {
      auto it = bids.find(level);
      if (it == bids.end()) {
        return -1;
      }
      std::int64_t totalQuantity = 0;
      for (const Order &order : it->second) {
        totalQuantity += order.quantity;
      }
      return totalQuantity;
    } else if (side == Side::Ask) {
      auto it = ask.find(level);
      if (it == ask.end()) {
        return -1;
      }
      std::int64_t totalQuantity = 0;
      for (const Order &order : it->second) {
        totalQuantity += order.quantity;
      }
      return totalQuantity;
    }
    return -1;
  }

  // Fixed brace placement so ask-only books display properly, and marked const
  void ShowBook() const {
    if (!bids.empty()) {
      std::cout << "-----Bid Side-----\n";
      for (const auto &[price, orders] : bids) {
        std::cout << "Level: " << price << "\n";
        for (const Order &order : orders) {
          std::cout << "  ID: " << order.id << "\n"
                    << "  Price: " << order.price << "\n"
                    << "  Quantity: " << order.quantity << "\n"
                    << "  Side: " << (order.side == Side::Bid ? "Bid" : "Ask") << "\n\n";
        }
      }
    } // <-- Closed bids block here before checking asks!

    if (!ask.empty()) {
      std::cout << "-----Ask Side-----\n";
      for (const auto &[price, orders] : ask) {
        std::cout << "Level: " << price << "\n";
        for (const Order &order : orders) {
          std::cout << "  ID: " << order.id << "\n"
                    << "  Price: " << order.price << "\n"
                    << "  Quantity: " << order.quantity << "\n"
                    << "  Side: " << (order.side == Side::Bid ? "Bid" : "Ask") << "\n\n";
        }
      }
    }
  }
};

// Helper to verify ShowBook() output and const-correctness
std::string captureBookOutput(const OrderBook &book) {
  std::ostringstream oss;
  std::streambuf *oldCout = std::cout.rdbuf(oss.rdbuf());
  book.ShowBook();
  std::cout.rdbuf(oldCout);
  return oss.str();
}

void runTests() {
  // 1. Empty book -> Valid
  {
    const OrderBook book;
    assert(book.isValidBook());
  }

  // 2. Bid-only book -> Valid
  {
    OrderBook book;
    assert(book.insertOrder({1001, 10000, 40, Side::Bid}));
    assert(book.insertOrder({1002, 9900, 25, Side::Bid}));

    const OrderBook& constBook = book;
    assert(constBook.isValidBook());
  }

  // 3. Ask-only book -> Valid
  {
    OrderBook book;
    assert(book.insertOrder({1001, 10200, 40, Side::Ask}));
    assert(book.insertOrder({1002, 10300, 25, Side::Ask}));

    const OrderBook& constBook = book;
    assert(constBook.isValidBook());
  }

  // 4. Two-sided book -> Valid
  {
    OrderBook book;
    assert(book.insertOrder({1001, 10000, 40, Side::Bid}));
    assert(book.insertOrder({1002, 9900, 30, Side::Bid}));
    assert(book.insertOrder({1003, 10100, 20, Side::Ask}));
    assert(book.insertOrder({1004, 10200, 50, Side::Ask}));

    const OrderBook& constBook = book;
    assert(constBook.isValidBook());
  }

  // 5. Multiple orders at the same price -> Valid
  {
    OrderBook book;
    assert(book.insertOrder({1001, 10000, 10, Side::Bid}));
    assert(book.insertOrder({1002, 10000, 20, Side::Bid}));
    assert(book.insertOrder({1003, 10000, 30, Side::Bid}));
    assert(book.insertOrder({1004, 10200, 15, Side::Ask}));
    assert(book.insertOrder({1005, 10200, 25, Side::Ask}));

    const OrderBook& constBook = book;
    assert(constBook.isValidBook());
  }

  // 6. Invalid insertion rejected -> Book remains valid
  {
    OrderBook book;
    assert(book.insertOrder({1001, 10200, 40, Side::Ask}));
    assert(!book.insertOrder({-1, 10200, 40, Side::Ask}));                 // Invalid ID
    assert(!book.insertOrder({1002, 0, 40, Side::Bid}));                   // Invalid price
    assert(!book.insertOrder({1003, 10000, -5, Side::Bid}));               // Invalid quantity
    assert(!book.insertOrder({1004, 10000, 10, static_cast<Side>(99)}));   // Invalid side

    const OrderBook& constBook = book;
    assert(constBook.isValidBook());
  }

  // 7. Missing-price retrieval -> Book remains valid (and no empty level created)
  {
    OrderBook book;
    assert(book.insertOrder({1001, 10000, 40, Side::Bid}));
    assert(book.insertOrder({1002, 10200, 40, Side::Ask}));

    assert(book.getQuantity(10300, Side::Ask) == -1);
    assert(book.getQuantity(9800, Side::Bid) == -1);

    const OrderBook& constBook = book;
    assert(constBook.isValidBook());
  }

  // 8. Large aggregate quantities -> Valid (exceeds 32-bit int max)
  {
    OrderBook book;
    assert(book.insertOrder({1001, 10200, 2000000000, Side::Ask}));
    assert(book.insertOrder({1002, 10200, 2000000000, Side::Ask}));

    std::int64_t totalAskQty = book.getQuantity(10200, Side::Ask);
    assert(totalAskQty == 4000000000LL);

    const OrderBook& constBook = book;
    assert(constBook.isValidBook());
  }

  std::cout << "All assertions passed!\n";
}


int main() {
  runTests();
  return 0;
}

