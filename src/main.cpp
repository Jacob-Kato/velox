#include <cassert>
#include <iostream>
#include <map>
#include <deque>
#include <optional>
#include <limits>
#include <sstream>
#include <string>
#include <cstdint>
#include <functional>

enum class Side {bid,ask};

struct Order{
  int id;
  int price;
  int quantity;
  Side side;
};

using PriceLevel = std::deque<Order>;
using BidBook = std::map<int,PriceLevel, std::greater<int>>;
using AskBook = std::map<int,PriceLevel, std::less<int>>;

bool isValid(const Order &order){
    if(order.id > 0 && order.price > 0 &&
      order.quantity > 0 && (order.side
        == Side::bid || order.side == Side::ask)){
        return true;
    }else{return false;}
}

bool executeOrder(Order &order, int amout){
  if(isValid(order) && amout > 0 && amout <= 
    order.quantity){
    order.quantity -= amout;
    return true;
  }else{return false;}

}



class OrderBook;

class BookTest {
public:
    static void corruptInsertBid(OrderBook& book, int keyPrice, const Order& order);
    static void corruptInsertAsk(OrderBook& book, int keyPrice, const Order& order);
    static void createEmptyBidLevel(OrderBook& book, int keyPrice);
    static void createEmptyAskLevel(OrderBook& book, int keyPrice);
};



class OrderBook{
  BidBook bids;
  AskBook asks;
  friend class BookTest;
public:
  OrderBook () = default;
  
  bool isValidBook() const {
    for (const auto& [priceLevel, orders] : bids) {
        if (orders.empty()) {
            return false;
        }
        for (const auto& order : orders) {
            if (!isValid(order) || order.price != priceLevel || order.side != Side::bid) {
                return false;
            }
        }
    }

    for (const auto& [priceLevel, orders] : asks) {
        if (orders.empty()) {
            return false;
        }
        for (const auto& order : orders) {
            if (!isValid(order) || order.price != priceLevel || order.side != Side::ask) {
                return false;
          }
        }
      }
    return true;
  }

  std::optional<int> getBestBid() const {
    if (bids.empty()) {
        return std::nullopt;
    }
    return bids.begin()->first;
  }
  
  std::optional<int> getBestAsk() const {
    if (asks.empty()) {
        return std::nullopt;
    }
    return asks.begin()->first;
  }
  
  std::optional<int> getSpread() const{
    const auto bestBid = getBestBid();
    const auto bestAsk = getBestAsk();
    if(!bestBid || !bestAsk){
      return std::nullopt;
    }
    return *bestAsk - *bestBid;
  }
  
  std::optional<std::uint64_t> getQuantity(int level, Side side) const{
    if(side !=  Side::bid && side != Side::ask){
      return std::nullopt;
    }
    
    if( side == Side::bid){
      const auto it = bids.find(level);
      if(it == bids.end() || it->second.empty()){
        return std::nullopt;
      }
      std::uint64_t quantity = 0;
      for(const auto &order:it->second){
        quantity += static_cast<std::uint64_t>(order.quantity);
      }
    return quantity;
    }
    
    if( side == Side::ask){
      const auto it = asks.find(level);
      if(it == asks.end() || it->second.empty()){
        return std::nullopt;
      }
      std::uint64_t quantity = 0;
      for(const auto &order:it->second){
        quantity += static_cast<std::uint64_t>(order.quantity);
      }
    return quantity;
    }
    return std::nullopt;
  }
  
  bool insertOrder(const Order &order){
    if(!isValid(order)){
      return false;
    }
    if(order.side == Side::bid){
      bids[order.price].push_back(order);
      return true;
    }else if(order.side == Side::ask){
      asks[order.price].push_back(order);
      return true;
    }
    return false;
  }
  
  void showBook() const {
    if(!isValidBook()){
      return;
    }
    std::cout<<"--Bid Side--"<<"\n";
    for(const auto& [PriceLevel, orders]: bids){
      std::cout<<"Price Level: "<<PriceLevel<<"\n";
      for(const auto &order: orders){
        std::cout<<"Id: "<< order.id<<"\n"
                 <<"Price: "<<order.price<<"\n"
                 <<"Quantity: "<<order.quantity<<"\n"
                 <<"Side: Bid"<<"\n";
        std::cout<<"\n";
      }
    
    }
    std::cout<<"--Ask Side--"<<"\n";
    for(const auto& [PriceLevel, orders]: asks){
      std::cout<<"Price Level: "<<PriceLevel<<"\n";
      for(const auto &order: orders){
        std::cout<<"Id: "<< order.id<<"\n"
                 <<"Price: "<<order.price<<"\n"
                 <<"Quantity: "<<order.quantity<<"\n"
                 <<"Side: Ask"<<"\n";
        std::cout<<"\n";
      }
      std::cout<<"\n";
    }
  }
  
};

void BookTest::corruptInsertBid(OrderBook& book, int keyPrice, const Order& order) {
    book.bids[keyPrice].push_back(order);
}

void BookTest::corruptInsertAsk(OrderBook& book, int keyPrice, const Order& order) {
    book.asks[keyPrice].push_back(order);
}

void BookTest::createEmptyBidLevel(OrderBook& book, int keyPrice) {
    book.bids[keyPrice];
}

void BookTest::createEmptyAskLevel(OrderBook& book, int keyPrice) {
    book.asks[keyPrice];
}

std::string captureDisplay(const OrderBook& book) {
    std::ostringstream oss;
    std::streambuf* oldBuf = std::cout.rdbuf(oss.rdbuf());
    book.showBook();
    std::cout.rdbuf(oldBuf);
    return oss.str();
}

void runtest() {
    // 1. Completely empty book
    {
        OrderBook book;
        assert(book.isValidBook());
        assert(!book.getBestBid().has_value());
        assert(!book.getBestAsk().has_value());
        assert(!book.getSpread().has_value());
        assert(!book.getQuantity(100, Side::bid).has_value());
        assert(!book.getQuantity(100, Side::ask).has_value());
    }

    // 2. Bid-only book
    {
        OrderBook book;
        const bool ok1 = book.insertOrder({1, 100, 10, Side::bid});
        const bool ok2 = book.insertOrder({2, 105, 20, Side::bid});
        assert(ok1 && ok2);

        assert(book.isValidBook());
        assert(book.getBestBid() == 105);
        assert(!book.getBestAsk().has_value());
        assert(!book.getSpread().has_value());
        assert(book.getQuantity(105, Side::bid) == 20);
        assert(!book.getQuantity(105, Side::ask).has_value());
    }

    // 3. Ask-only book
    {
        OrderBook book;
        const bool ok1 = book.insertOrder({1, 110, 15, Side::ask});
        const bool ok2 = book.insertOrder({2, 108, 25, Side::ask});
        assert(ok1 && ok2);

        assert(book.isValidBook());
        assert(!book.getBestBid().has_value());
        assert(book.getBestAsk() == 108);
        assert(!book.getSpread().has_value());
        assert(book.getQuantity(108, Side::ask) == 25);
        assert(!book.getQuantity(108, Side::bid).has_value());
    }

    // 4. Two-sided book, zero spread, and negative spread
    {
        OrderBook book;
        const bool ok1 = book.insertOrder({1, 100, 10, Side::bid});
        const bool ok2 = book.insertOrder({2, 102, 15, Side::bid});
        const bool ok3 = book.insertOrder({3, 102, 35, Side::bid});
        const bool ok4 = book.insertOrder({4, 106, 20, Side::ask});
        const bool ok5 = book.insertOrder({5, 106, 30, Side::ask});
        const bool ok6 = book.insertOrder({6, 110, 40, Side::ask});
        assert(ok1 && ok2 && ok3 && ok4 && ok5 && ok6);

        assert(book.isValidBook());
        assert(book.getBestBid() == 102);
        assert(book.getBestAsk() == 106);
        assert(book.getSpread() == 4);
        assert(book.getQuantity(102, Side::bid) == 50);
        assert(book.getQuantity(100, Side::bid) == 10);
        assert(book.getQuantity(106, Side::ask) == 50);
        assert(book.getQuantity(110, Side::ask) == 40);
        assert(!book.getQuantity(999, Side::bid).has_value());

        // Zero spread
        const bool ok7 = book.insertOrder({7, 106, 5, Side::bid});
        assert(ok7);
        assert(book.getSpread().has_value());
        assert(book.getSpread() == 0);

        // Negative spread (-1)
        const bool ok8 = book.insertOrder({8, 107, 5, Side::bid});
        assert(ok8);
        assert(book.getSpread().has_value());
        assert(book.getSpread() == -1);
    }

    // 5. Invalid order insertions and invalid Side queries
    {
        OrderBook book;
        const bool bad1 = book.insertOrder({0, 100, 10, Side::bid});
        const bool bad2 = book.insertOrder({-1, 100, 10, Side::bid});
        const bool bad3 = book.insertOrder({1, 0, 10, Side::bid});
        const bool bad4 = book.insertOrder({1, -50, 10, Side::ask});
        const bool bad5 = book.insertOrder({1, 100, 0, Side::bid});
        const bool bad6 = book.insertOrder({1, 100, -5, Side::ask});
        const bool bad7 = book.insertOrder({1, 100, 10, static_cast<Side>(99)});
        assert(!bad1 && !bad2 && !bad3 && !bad4 && !bad5 && !bad6 && !bad7);

        assert(book.isValidBook());
        assert(!book.getBestBid().has_value());
        assert(!book.getBestAsk().has_value());
        assert(!book.getQuantity(100, static_cast<Side>(99)).has_value());
    }

    // 6. Large aggregate quantities exceeding 32-bit int max
    {
        OrderBook book;
        const int maxInt = std::numeric_limits<int>::max();
        const bool ok1 = book.insertOrder({1, 200, maxInt, Side::bid});
        const bool ok2 = book.insertOrder({2, 200, maxInt, Side::bid});
        assert(ok1 && ok2);

        const std::uint64_t expected = static_cast<std::uint64_t>(maxInt) * 2ULL;
        assert(book.getQuantity(200, Side::bid) == expected);
    }

    // 7. Corrupted state: empty price level deque
    {
        OrderBook bidBook;
        BookTest::createEmptyBidLevel(bidBook, 100);
        assert(!bidBook.isValidBook());

        OrderBook askBook;
        BookTest::createEmptyAskLevel(askBook, 100);
        assert(!askBook.isValidBook());
    }

    // 8. Corrupted state: order price does not match map key
    {
        OrderBook book;
        BookTest::corruptInsertAsk(book, 105, {1, 106, 10, Side::ask});
        assert(!book.isValidBook());
    }

    // 9. Corrupted state: order side does not match book container
    {
        OrderBook book;
        BookTest::corruptInsertBid(book, 100, {1, 100, 10, Side::ask});
        assert(!book.isValidBook());
    }

    // 10. Corrupted state: invalid order fields stored directly in map
    {
        OrderBook book;
        BookTest::corruptInsertAsk(book, 105, {1, 105, 0, Side::ask});
        assert(!book.isValidBook());
    }

    // 11. Partial and complete order execution
    {
        Order o{10, 500, 30, Side::bid};

        const bool partialOk = executeOrder(o, 12);
        assert(partialOk);
        assert(o.quantity == 18);
        assert(isValid(o));

        const bool completeOk = executeOrder(o, 18);
        assert(completeOk);
        assert(o.quantity == 0);
        assert(!isValid(o));
    }

    // 12. Invalid execution requests
    {
        Order o{11, 500, 20, Side::ask};

        const bool zeroExec = executeOrder(o, 0);
        const bool negExec = executeOrder(o, -5);
        const bool overExec = executeOrder(o, 25);
        assert(!zeroExec && !negExec && !overExec);
        assert(o.quantity == 20);

        const bool done = executeOrder(o, 20);
        assert(done);
        const bool postExec = executeOrder(o, 1);
        assert(!postExec);
        assert(o.quantity == 0);
    }

    // 13. Display accuracy & FIFO ordering (including const OrderBook check)
    {
        OrderBook book;
        const bool ok1 = book.insertOrder({101, 5000, 10, Side::bid});
        const bool ok2 = book.insertOrder({102, 5000, 15, Side::bid});
        const bool ok3 = book.insertOrder({201, 5100, 20, Side::ask});
        const bool ok4 = book.insertOrder({202, 5100, 25, Side::ask});
        assert(ok1 && ok2 && ok3 && ok4);

        const OrderBook& constBook = book;
        const std::string output = captureDisplay(constBook);

        assert(output.find("Side: Bid") != std::string::npos);
        assert(output.find("Side: Ask") != std::string::npos);

        const std::size_t pos101 = output.find("Id: 101");
        const std::size_t pos102 = output.find("Id: 102");
        const std::size_t pos201 = output.find("Id: 201");
        const std::size_t pos202 = output.find("Id: 202");
        assert(pos101 != std::string::npos && pos102 != std::string::npos && pos101 < pos102);
        assert(pos201 != std::string::npos && pos202 != std::string::npos && pos201 < pos202);
    }

    // 14. Complete 12-order scenario
    {
        OrderBook book;
        const bool r1  = book.insertOrder({501, 10050, 30, Side::bid});
        const bool r2  = book.insertOrder({502, 10300, 25, Side::ask});
        const bool r3  = book.insertOrder({503, 10200, 40, Side::bid});
        const bool r4  = book.insertOrder({504, 10400, 15, Side::ask});
        const bool r5  = book.insertOrder({505, 10050, 20, Side::bid});
        const bool r6  = book.insertOrder({506, 10300, 50, Side::ask});
        const bool r7  = book.insertOrder({507, 10100, 60, Side::bid});
        const bool r8  = book.insertOrder({508, 10250, 10, Side::ask});
        const bool r9  = book.insertOrder({509, 10200, 35, Side::bid});
        const bool r10 = book.insertOrder({510, 10400, 45, Side::ask});
        const bool r11 = book.insertOrder({511, 9900, 100, Side::bid});
        const bool r12 = book.insertOrder({512, 10500, 80, Side::ask});
        assert(r1 && r2 && r3 && r4 && r5 && r6 && r7 && r8 && r9 && r10 && r11 && r12);

        assert(book.isValidBook());
        assert(book.getBestBid() == 10200);
        assert(book.getBestAsk() == 10250);
        assert(book.getSpread() == 50);

        assert(book.getQuantity(10200, Side::bid) == 75);
        assert(book.getQuantity(10100, Side::bid) == 60);
        assert(book.getQuantity(10050, Side::bid) == 50);
        assert(book.getQuantity(9900, Side::bid) == 100);

        assert(book.getQuantity(10250, Side::ask) == 10);
        assert(book.getQuantity(10300, Side::ask) == 75);
        assert(book.getQuantity(10400, Side::ask) == 60);
        assert(book.getQuantity(10500, Side::ask) == 80);
    }

    std::cout << "All tests passed!\n";
}

int main() {
    runtest();

    OrderBook book;
    const Order orders[] = {
        {501, 10050, 30, Side::bid},
        {502, 10300, 25, Side::ask},
        {503, 10200, 40, Side::bid},
        {504, 10400, 15, Side::ask},
        {505, 10050, 20, Side::bid},
        {506, 10300, 50, Side::ask},
        {507, 10100, 60, Side::bid},
        {508, 10250, 10, Side::ask},
        {509, 10200, 35, Side::bid},
        {510, 10400, 45, Side::ask},
        {511, 9900, 100, Side::bid},
        {512, 10500, 80, Side::ask}
    };

    for (const auto& order : orders) {
        const bool inserted = book.insertOrder(order);
        assert(inserted);
    }

    assert(book.isValidBook());
    book.showBook();

    const auto bestBid = book.getBestBid();
    const auto bestAsk = book.getBestAsk();
    const auto spread = book.getSpread();

    if (bestBid.has_value()) {
        std::cout << "best bid: " << *bestBid << "\n";
    } else {
      std::cout << "best bid: N/A\n";
    }
    if (bestAsk.has_value()) {
      std::cout << "best ask: " << *bestAsk << "\n";
    } else {
      std::cout << "best ask: N/A\n";
    }
    if (spread.has_value()) {
      std::cout << "spread: " << *spread << "\n";
    } else {
      std::cout << "spread: N/A\n";
    }
return 0;
}
