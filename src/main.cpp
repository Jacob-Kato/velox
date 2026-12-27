#include <cassert>
#include <cstdint>
#include <deque>
#include <functional>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>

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

  friend struct OrderBookTestAccess;

public:
  OrderBook() = default;

  bool isValid(const Order &order) const {
    return order.id > 0 &&
           order.price > 0 &&
           order.quantity > 0 &&
           (order.side == Side::Bid || order.side == Side::Ask);
  }

  bool isValidBook() const {
    for (const auto &[levelPrice, orders] : bids) {
      if (orders.empty()) {
        return false;
      }
      for (const auto &order : orders) {
        if (!isValid(order) || order.price != levelPrice || order.side != Side::Bid) {
          return false;
        }
      }
    }

    for (const auto &[levelPrice, orders] : ask) {
      if (orders.empty()) {
        return false;
      }
      for (const auto &order : orders) {
        if (!isValid(order) || order.price != levelPrice || order.side != Side::Ask) {
          return false;
        }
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

  int getBestbid() const {
    if (bids.empty()) {
      return -1;
    }
    return bids.begin()->first;
  }

  int getBestask() const {
    if (ask.empty()) {
      return -1;
    }
    return ask.begin()->first;
  }

  std::optional<int> getSpread() const {
    if (bids.empty() || ask.empty()) {
      return std::nullopt;
    }
    return ask.begin()->first - bids.begin()->first;
  }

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
    }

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

// White-box test helper to inject malformed states directly into private maps
struct OrderBookTestAccess {
  static BidBook &bids(OrderBook &book) { return book.bids; }
  static AskBook &ask(OrderBook &book) { return book.ask; }
};

void runValidTests() {
  // 1. Empty book -> Valid
  {
    const OrderBook book;
    assert(book.isValidBook());
  }

  // 2. Bid-only book -> Valid
  {
    OrderBook book;
    bool ok1 = book.insertOrder({1001, 10000, 40, Side::Bid});
    bool ok2 = book.insertOrder({1002, 9900, 25, Side::Bid});
    assert(ok1 && ok2);

    const OrderBook &constBook = book;
    assert(constBook.isValidBook());
  }

  // 3. Ask-only book -> Valid
  {
    OrderBook book;
    bool ok1 = book.insertOrder({1001, 10200, 40, Side::Ask});
    bool ok2 = book.insertOrder({1002, 10300, 25, Side::Ask});
    assert(ok1 && ok2);

    const OrderBook &constBook = book;
    assert(constBook.isValidBook());
  }

  // 4. Two-sided book -> Valid
  {
    OrderBook book;
    bool ok1 = book.insertOrder({1001, 10000, 40, Side::Bid});
    bool ok2 = book.insertOrder({1002, 9900, 30, Side::Bid});
    bool ok3 = book.insertOrder({1003, 10100, 20, Side::Ask});
    bool ok4 = book.insertOrder({1004, 10200, 50, Side::Ask});
    assert(ok1 && ok2 && ok3 && ok4);

    const OrderBook &constBook = book;
    assert(constBook.isValidBook());
  }

  // 5. Multiple orders at the same price -> Valid
  {
    OrderBook book;
    bool ok1 = book.insertOrder({1001, 10000, 10, Side::Bid});
    bool ok2 = book.insertOrder({1002, 10000, 20, Side::Bid});
    bool ok3 = book.insertOrder({1003, 10000, 30, Side::Bid});
    bool ok4 = book.insertOrder({1004, 10200, 15, Side::Ask});
    bool ok5 = book.insertOrder({1005, 10200, 25, Side::Ask});
    assert(ok1 && ok2 && ok3 && ok4 && ok5);

    const OrderBook &constBook = book;
    assert(constBook.isValidBook());
  }

  // 6. Invalid insertion rejected -> Book remains valid
  {
    OrderBook book;
    bool validInsert = book.insertOrder({1001, 10200, 40, Side::Ask});
    bool badId = book.insertOrder({-1, 10200, 40, Side::Ask});
    bool badPrice = book.insertOrder({1002, 0, 40, Side::Bid});
    bool badQty = book.insertOrder({1003, 10000, -5, Side::Bid});
    bool badSide = book.insertOrder({1004, 10000, 10, static_cast<Side>(99)});
    assert(validInsert && !badId && !badPrice && !badQty && !badSide);

    const OrderBook &constBook = book;
    assert(constBook.isValidBook());
  }

  // 7. Missing-price retrieval -> Book remains valid
  {
    OrderBook book;
    bool ok1 = book.insertOrder({1001, 10000, 40, Side::Bid});
    bool ok2 = book.insertOrder({1002, 10200, 40, Side::Ask});
    assert(ok1 && ok2);

    std::int64_t missingAsk = book.getQuantity(10300, Side::Ask);
    std::int64_t missingBid = book.getQuantity(9800, Side::Bid);
    assert(missingAsk == -1 && missingBid == -1);

    const OrderBook &constBook = book;
    assert(constBook.isValidBook());
  }

  // 8. Large aggregate quantities -> Valid
  {
    OrderBook book;
    bool ok1 = book.insertOrder({1001, 10200, 2000000000, Side::Ask});
    bool ok2 = book.insertOrder({1002, 10200, 2000000000, Side::Ask});
    assert(ok1 && ok2);

    std::int64_t totalAskQty = book.getQuantity(10200, Side::Ask);
    assert(totalAskQty == 4000000000LL);

    const OrderBook &constBook = book;
    assert(constBook.isValidBook());
  }
}

void runCorruptedTests() {
  // --- Bid-side corrupted states (7 cases) ---
  {
    OrderBook book;
    OrderBookTestAccess::bids(book)[10000]; // Empty price level
    assert(!book.isValidBook());
  }
  {
    OrderBook book;
    OrderBookTestAccess::bids(book)[10000].push_back({0, 10000, 10, Side::Bid}); // Invalid ID
    assert(!book.isValidBook());
  }
  {
    OrderBook book;
    OrderBookTestAccess::bids(book)[-100].push_back({1, -100, 10, Side::Bid}); // Invalid price
    assert(!book.isValidBook());
  }
  {
    OrderBook book;
    OrderBookTestAccess::bids(book)[10000].push_back({1, 10000, 0, Side::Bid}); // Zero quantity
    assert(!book.isValidBook());
  }
  {
    OrderBook book;
    OrderBookTestAccess::bids(book)[10000].push_back({1, 10000, 10, static_cast<Side>(99)}); // Invalid enum
    assert(!book.isValidBook());
  }
  {
    OrderBook book;
    OrderBookTestAccess::bids(book)[10000].push_back({1, 9900, 10, Side::Bid}); // Mismatched price key
    assert(!book.isValidBook());
  }
  {
    OrderBook book;
    OrderBookTestAccess::bids(book)[10000].push_back({1, 10000, 10, Side::Ask}); // Incorrect side
    assert(!book.isValidBook());
  }

  // --- Ask-side corrupted states (7 cases) ---
  {
    OrderBook book;
    OrderBookTestAccess::ask(book)[10200]; // Empty price level
    assert(!book.isValidBook());
  }
  {
    OrderBook book;
    OrderBookTestAccess::ask(book)[10200].push_back({-5, 10200, 10, Side::Ask}); // Invalid ID
    assert(!book.isValidBook());
  }
  {
    OrderBook book;
    OrderBookTestAccess::ask(book)[0].push_back({1, 0, 10, Side::Ask}); // Invalid price
    assert(!book.isValidBook());
  }
  {
    OrderBook book;
    OrderBookTestAccess::ask(book)[10200].push_back({1, 10200, 0, Side::Ask}); // Zero quantity
    assert(!book.isValidBook());
  }
  {
    OrderBook book;
    OrderBookTestAccess::ask(book)[10200].push_back({1, 10200, 10, static_cast<Side>(99)}); // Invalid enum
    assert(!book.isValidBook());
  }
  {
    OrderBook book;
    OrderBookTestAccess::ask(book)[10200].push_back({1, 10300, 10, Side::Ask}); // Mismatched price key
    assert(!book.isValidBook());
  }
  {
    OrderBook book;
    OrderBookTestAccess::ask(book)[10200].push_back({1, 10200, 10, Side::Bid}); // Incorrect side
    assert(!book.isValidBook());
  }
}

int main() {
  runValidTests();
  runCorruptedTests();
  std::cout << "All assertions passed!\n";
  return 0;
}

