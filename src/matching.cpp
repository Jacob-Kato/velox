#include <iostream>
#include <cassert>
#include <optional> 
#include <algorithm>

enum class Side{bid,ask};

struct Order {
  int id;
  int price;
  int quantity;
  Side side;
};
struct Traded{
  int bidid;
  int askid;
  int executionprice;
  int executionquantity;
  Side aggressorside;
};

bool isValid(const Order &order){
  if(order.id > 0 && order.price > 0
    && order.quantity > 0 && (order.side
      == Side::bid || order.side == Side::ask))
      {return true;}
  return false;
}

bool matchingOrder(const Order &order, const Order &resting) {
  if (!isValid(order) || !isValid(resting) || order.side == resting.side) {
    return false;
  }

  if (order.side == Side::bid) {
    return order.price >= resting.price; // Buyer willing to pay >= seller's ask
  }
  
  return order.price <= resting.price;   // Seller willing to accept <= buyer's bid
}

std::optional<Traded> potentialTrade(const Order &incoming, const Order &resting) {
  if (!matchingOrder(incoming, resting)) {
    return std::nullopt;
  }

  Traded record;
  record.executionprice = resting.price;
  record.executionquantity = std::min(incoming.quantity, resting.quantity);
  record.aggressorside = incoming.side;

  if (incoming.side == Side::bid) {
    record.bidid = incoming.id;
    record.askid = resting.id;
  } else {
    record.bidid = resting.id;
    record.askid = incoming.id;
  }

  return record;
}

std::optional<Traded> executeTrade(Order &incoming, Order &resting) {
  auto tradeOpt = potentialTrade(incoming, resting);
  if (!tradeOpt) {
    return std::nullopt;
  }

  Traded executeRecord = *tradeOpt;
  incoming.quantity -= executeRecord.executionquantity;
  resting.quantity -= executeRecord.executionquantity;

  return executeRecord;
}


void test() {
  // Helper lambda to verify both orders remain completely unchanged
  auto verifyUnchanged = [](const Order &actual, const Order &expected) {
    assert(actual.id == expected.id);
    assert(actual.price == expected.price);
    assert(actual.quantity == expected.quantity);
    assert(actual.side == expected.side);
  };

  // Helper lambda to verify non-quantity fields remain unchanged
  auto verifyNonQuantityUnchanged = [](const Order &actual, const Order &expected) {
    assert(actual.id == expected.id);
    assert(actual.price == expected.price);
    assert(actual.side == expected.side);
  };

  // Test 1: Crossed bid, incoming larger than resting (resting fully filled)
  {
    Order incoming{1, 10300, 70, Side::bid};
    Order resting{2, 10200, 40, Side::ask};
    Order incomingCopy = incoming;
    Order restingCopy = resting;

    auto trade = executeTrade(incoming, resting);
    assert(trade.has_value());
    assert(trade->executionprice == 10200);
    assert(trade->executionquantity == 40);
    assert(trade->bidid == 1);
    assert(trade->askid == 2);
    assert(trade->aggressorside == Side::bid);

    assert(incoming.quantity == 30);
    assert(resting.quantity == 0);
    assert(incoming.quantity + resting.quantity + (2 * trade->executionquantity) ==
           incomingCopy.quantity + restingCopy.quantity);
    verifyNonQuantityUnchanged(incoming, incomingCopy);
    verifyNonQuantityUnchanged(resting, restingCopy);
  }

  // Test 2: Crossed bid, incoming smaller than resting (incoming fully filled)
  {
    Order incoming{1, 10300, 20, Side::bid};
    Order resting{2, 10200, 40, Side::ask};
    Order incomingCopy = incoming;
    Order restingCopy = resting;

    auto trade = executeTrade(incoming, resting);
    assert(trade.has_value());
    assert(trade->executionprice == 10200);
    assert(trade->executionquantity == 20);
    assert(trade->bidid == 1);
    assert(trade->askid == 2);
    assert(trade->aggressorside == Side::bid);

    assert(incoming.quantity == 0);
    assert(resting.quantity == 20);
    assert(incoming.quantity + resting.quantity + (2 * trade->executionquantity) ==
           incomingCopy.quantity + restingCopy.quantity);
    verifyNonQuantityUnchanged(incoming, incomingCopy);
    verifyNonQuantityUnchanged(resting, restingCopy);
  }

  // Test 3: Crossed bid, equal quantities (both fully filled)
  {
    Order incoming{1, 10300, 40, Side::bid};
    Order resting{2, 10200, 40, Side::ask};
    Order incomingCopy = incoming;
    Order restingCopy = resting;

    auto trade = executeTrade(incoming, resting);
    assert(trade.has_value());
    assert(trade->executionprice == 10200);
    assert(trade->executionquantity == 40);
    assert(trade->bidid == 1);
    assert(trade->askid == 2);
    assert(trade->aggressorside == Side::bid);

    assert(incoming.quantity == 0);
    assert(resting.quantity == 0);
    assert(incoming.quantity + resting.quantity + (2 * trade->executionquantity) ==
           incomingCopy.quantity + restingCopy.quantity);
    verifyNonQuantityUnchanged(incoming, incomingCopy);
    verifyNonQuantityUnchanged(resting, restingCopy);
  }

  // Test 4: Crossed ask, incoming larger than resting (resting fully filled)
  {
    Order incoming{1, 10100, 70, Side::ask};
    Order resting{2, 10200, 40, Side::bid};
    Order incomingCopy = incoming;
    Order restingCopy = resting;

    auto trade = executeTrade(incoming, resting);
    assert(trade.has_value());
    assert(trade->executionprice == 10200);
    assert(trade->executionquantity == 40);
    assert(trade->bidid == 2);
    assert(trade->askid == 1);
    assert(trade->aggressorside == Side::ask);

    assert(incoming.quantity == 30);
    assert(resting.quantity == 0);
    assert(incoming.quantity + resting.quantity + (2 * trade->executionquantity) ==
           incomingCopy.quantity + restingCopy.quantity);
    verifyNonQuantityUnchanged(incoming, incomingCopy);
    verifyNonQuantityUnchanged(resting, restingCopy);
  }

  // Test 5: Crossed ask, incoming smaller than resting (incoming fully filled)
  {
    Order incoming{1, 10100, 20, Side::ask};
    Order resting{2, 10200, 40, Side::bid};
    Order incomingCopy = incoming;
    Order restingCopy = resting;

    auto trade = executeTrade(incoming, resting);
    assert(trade.has_value());
    assert(trade->executionprice == 10200);
    assert(trade->executionquantity == 20);
    assert(trade->bidid == 2);
    assert(trade->askid == 1);
    assert(trade->aggressorside == Side::ask);

    assert(incoming.quantity == 0);
    assert(resting.quantity == 20);
    assert(incoming.quantity + resting.quantity + (2 * trade->executionquantity) ==
           incomingCopy.quantity + restingCopy.quantity);
    verifyNonQuantityUnchanged(incoming, incomingCopy);
    verifyNonQuantityUnchanged(resting, restingCopy);
  }

  // Test 6: Crossed ask, equal quantities (both fully filled)
  {
    Order incoming{1, 10100, 40, Side::ask};
    Order resting{2, 10200, 40, Side::bid};
    Order incomingCopy = incoming;
    Order restingCopy = resting;

    auto trade = executeTrade(incoming, resting);
    assert(trade.has_value());
    assert(trade->executionprice == 10200);
    assert(trade->executionquantity == 40);
    assert(trade->bidid == 2);
    assert(trade->askid == 1);
    assert(trade->aggressorside == Side::ask);

    assert(incoming.quantity == 0);
    assert(resting.quantity == 0);
    assert(incoming.quantity + resting.quantity + (2 * trade->executionquantity) ==
           incomingCopy.quantity + restingCopy.quantity);
    verifyNonQuantityUnchanged(incoming, incomingCopy);
    verifyNonQuantityUnchanged(resting, restingCopy);
  }

  // Test 7: Locked book (incoming bid == resting ask)
  {
    Order incoming{1, 10200, 30, Side::bid};
    Order resting{2, 10200, 30, Side::ask};
    Order incomingCopy = incoming;
    Order restingCopy = resting;

    auto trade = executeTrade(incoming, resting);
    assert(trade.has_value());
    assert(trade->executionprice == 10200);
    assert(trade->executionquantity == 30);
    assert(trade->bidid == 1);
    assert(trade->askid == 2);
    assert(trade->aggressorside == Side::bid);

    assert(incoming.quantity == 0);
    assert(resting.quantity == 0);
    assert(incoming.quantity + resting.quantity + (2 * trade->executionquantity) ==
           incomingCopy.quantity + restingCopy.quantity);
    verifyNonQuantityUnchanged(incoming, incomingCopy);
    verifyNonQuantityUnchanged(resting, restingCopy);
  }

  // Test 8: Uncrossed book (incoming bid < resting ask) -> No trade
  {
    Order incoming{1, 10100, 30, Side::bid};
    Order resting{2, 10200, 30, Side::ask};
    Order incomingCopy = incoming;
    Order restingCopy = resting;

    auto trade = executeTrade(incoming, resting);
    assert(!trade.has_value());

    verifyUnchanged(incoming, incomingCopy);
    verifyUnchanged(resting, restingCopy);
  }

  // Test 9: Same side (both bids) -> No trade
  {
    Order incoming{1, 10300, 30, Side::bid};
    Order resting{2, 10200, 30, Side::bid};
    Order incomingCopy = incoming;
    Order restingCopy = resting;

    auto trade = executeTrade(incoming, resting);
    assert(!trade.has_value());

    verifyUnchanged(incoming, incomingCopy);
    verifyUnchanged(resting, restingCopy);
  }

  // Test 10: Invalid order (zero quantity) -> No trade
  {
    Order incoming{1, 10100, 0, Side::ask};
    Order resting{2, 10200, 30, Side::bid};
    Order incomingCopy = incoming;
    Order restingCopy = resting;

    auto trade = executeTrade(incoming, resting);
    assert(!trade.has_value());

    verifyUnchanged(incoming, incomingCopy);
    verifyUnchanged(resting, restingCopy);
  }

  std::cout << "All 10 executeTrade tests passed!\n";
}



int main(){
  test();
  return 0;
}
