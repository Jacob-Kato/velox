#include <iostream>
#include <cassert>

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
}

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

void test() {
  // 1. Crossed bid (incoming bid > resting ask) -> Match
  {
    Order incoming{1, 10200, 10, Side::bid};
    Order resting{2, 10100, 10, Side::ask};
    bool result = matchingOrder(incoming, resting);
    assert(result);
  }
  // 2. Uncrossed bid (incoming bid < resting ask) -> No match
  {
    Order incoming{1, 10100, 10, Side::bid};
    Order resting{2, 10200, 10, Side::ask};
    bool result = matchingOrder(incoming, resting);
    assert(!result);
  }
  // 3. Locked bid (incoming bid == resting ask) -> Match
  {
    Order incoming{1, 10200, 10, Side::bid};
    Order resting{2, 10200, 10, Side::ask};
    bool result = matchingOrder(incoming, resting);
    assert(result);
  }
  // 4. Crossed ask (incoming ask < resting bid) -> Match
  {
    Order incoming{1, 10100, 10, Side::ask};
    Order resting{2, 10200, 10, Side::bid};
    bool result = matchingOrder(incoming, resting);
    assert(result);
  }
  // 5. Uncrossed ask (incoming ask > resting bid) -> No match
  {
    Order incoming{1, 10200, 10, Side::ask};
    Order resting{2, 10100, 10, Side::bid};
    bool result = matchingOrder(incoming, resting);
    assert(!result);
  }
  // 6. Locked ask (incoming ask == resting bid) -> Match
  {
    Order incoming{1, 10200, 10, Side::ask};
    Order resting{2, 10200, 10, Side::bid};
    bool result = matchingOrder(incoming, resting);
    assert(result);
  }
  // 7. Same side (both bids) -> No match
  {
    Order incoming{1, 10200, 10, Side::bid};
    Order resting{2, 10100, 10, Side::bid};
    bool result = matchingOrder(incoming, resting);
    assert(!result);
  }
  // 8. Same side (both asks) -> No match
  {
    Order incoming{1, 10100, 10, Side::ask};
    Order resting{2, 10200, 10, Side::ask};
    bool result = matchingOrder(incoming, resting);
    assert(!result);
  }
  // 9. Zero incoming price -> No match
  {
    Order incoming{1, 0, 10, Side::bid};
    Order resting{2, 10200, 10, Side::ask};
    bool result = matchingOrder(incoming, resting);
    assert(!result);
  }
  // 10. Negative resting price -> No match
  {
    Order incoming{1, 10100, 10, Side::ask};
    Order resting{2, -100, 10, Side::bid};
    bool result = matchingOrder(incoming, resting);
    assert(!result);
  }
  // 11. Invalid incoming ID -> No match
  {
    Order incoming{-1, 10100, 10, Side::ask};
    Order resting{2, 10200, 10, Side::bid};
    bool result = matchingOrder(incoming, resting);
    assert(!result);
  }
  // 12. Invalid enum value for Side -> No match
  {
    Order incoming{1, 10100, 10, static_cast<Side>(99)};
    Order resting{2, 10200, 10, Side::bid};
    bool result = matchingOrder(incoming, resting);
    assert(!result);
  }
  // 13. Negative incoming quantity -> No match
  {
    Order incoming{1, 10100, -10, Side::ask};
    Order resting{2, 10200, 10, Side::bid};
    bool result = matchingOrder(incoming, resting);
    assert(!result);
  }

  std::cout << "Valid" << "\n";
}


int main(){
  test();
  return 0;
}
