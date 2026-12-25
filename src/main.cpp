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
    return order.id > 0 &&
           order.price > 0 &&
           order.quantity > 0 &&
           (order.side == Side::Bid || order.side == Side::Ask);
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
  // 1. Completely empty book
  {
    const OrderBook book;
    assert(book.getBestbid() == -1);
    assert(book.getBestask() == -1);
    assert(!book.getSpread().has_value());
    assert(book.getQuantity(10100, Side::Bid) == -1);
    assert(book.getQuantity(10100, Side::Ask) == -1);
    assert(captureBookOutput(book).empty());
  }

  // 2a. Bid-only book
  {
    OrderBook book;
    assert(book.insertOrder({1001, 10100, 20, Side::Bid}));
    assert(book.insertOrder({1002, 10200, 10, Side::Bid}));

    const OrderBook &constBook = book;
    assert(constBook.getBestbid() == 10200);
    assert(constBook.getBestask() == -1);
    assert(!constBook.getSpread().has_value());

    std::string out = captureBookOutput(constBook);
    assert(out.find("-----Bid Side-----") != std::string::npos);
    assert(out.find("-----Ask Side-----") == std::string::npos);
  }

  // 2b. Ask-only book (Tests display & spread when bids are empty)
  {
    OrderBook book;
    assert(book.insertOrder({2001, 10400, 30, Side::Ask}));
    assert(book.insertOrder({2002, 10300, 40, Side::Ask}));

    const OrderBook &constBook = book;
    assert(constBook.getBestbid() == -1);
    assert(constBook.getBestask() == 10300);
    assert(!constBook.getSpread().has_value());

    std::string out = captureBookOutput(constBook);
    assert(out.find("-----Bid Side-----") == std::string::npos);
    assert(out.find("-----Ask Side-----") != std::string::npos);
    assert(out.find("ID: 2002") != std::string::npos);
  }

  // 3. Two-sided book & unambiguous spread (including negative/crossed spread)
  {
    OrderBook book;
    book.insertOrder({1001, 10100, 20, Side::Bid});
    book.insertOrder({1002, 10400, 30, Side::Ask});
    book.insertOrder({1003, 9900, 50, Side::Bid});
    book.insertOrder({1004, 10300, 40, Side::Ask});
    book.insertOrder({1007, 10200, 10, Side::Bid});

    const OrderBook &constBook = book;
    assert(constBook.getBestbid() == 10200);
    assert(constBook.getBestask() == 10300);
    assert(constBook.getSpread().has_value());
    assert(constBook.getSpread().value() == 100);

    // Crossed spread of -1 is clearly distinct from an empty book
    book.insertOrder({1009, 10301, 10, Side::Bid});
    assert(constBook.getSpread().has_value());
    assert(constBook.getSpread().value() == -1);
  }

  // 4. Multiple orders at same price -> FIFO priority verified via display order
  {
    OrderBook book;
    book.insertOrder({1001, 10100, 20, Side::Bid});
    book.insertOrder({1005, 10100, 15, Side::Bid});

    const OrderBook &constBook = book;
    assert(constBook.getQuantity(10100, Side::Bid) == 35);

    std::string out = captureBookOutput(constBook);
    assert(out.find("ID: 1001") < out.find("ID: 1005"));
  }

  // 5. Invalid order fields & invalid Side enum rejected
  {
    OrderBook book;
    assert(!book.insertOrder({0, 10100, 20, Side::Bid}));
    assert(!book.insertOrder({-5, 10100, 20, Side::Ask}));
    assert(!book.insertOrder({1001, 0, 20, Side::Bid}));
    assert(!book.insertOrder({1002, -100, 20, Side::Ask}));
    assert(!book.insertOrder({1001, 10100, 0, Side::Bid}));
    assert(!book.insertOrder({1002, 10100, -10, Side::Ask}));
    assert(!book.insertOrder({1001, 10100, 20, static_cast<Side>(99)}));

    const OrderBook &constBook = book;
    assert(constBook.getBestbid() == -1);
    assert(constBook.getBestask() == -1);
  }

  // 6. Large aggregate quantities exceeding 32-bit INT_MAX
  {
    OrderBook book;
    book.insertOrder({1, 10100, 1500000000, Side::Bid});
    book.insertOrder({2, 10100, 1500000000, Side::Bid});
    book.insertOrder({3, 10200, 2000000000, Side::Ask});
    book.insertOrder({4, 10200, 2000000000, Side::Ask});

    const OrderBook &constBook = book;
    assert(constBook.getQuantity(10100, Side::Bid) == 3000000000LL);
    assert(constBook.getQuantity(10200, Side::Ask) == 4000000000LL);
  }

  // 7. Nonexistent price & invalid side lookup -> No levels created
  {
    OrderBook book;
    book.insertOrder({1001, 10100, 20, Side::Bid});
    book.insertOrder({1004, 10300, 40, Side::Ask});

    const OrderBook &constBook = book;
    assert(constBook.getQuantity(99999, Side::Bid) == -1);
    assert(constBook.getQuantity(88888, Side::Ask) == -1);
    assert(constBook.getQuantity(10100, static_cast<Side>(99)) == -1);
    assert(constBook.getBestbid() == 10100);
    assert(constBook.getBestask() == 10300);
  }

  std::cout << "All assertions passed!\n";
}

int main() {
  runTests();
  return 0;
}

