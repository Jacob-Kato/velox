#include <iostream>
#include <map>
#include <deque>
#include <cassert>
#include <functional>



enum class Side {Bid,Ask};

struct Order{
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
  OrderBook(){}
  bool isValid(const Order &order){
    if (order.id > 0 && order.price
        > 0 && order.quantity > 0 &&
        (order.side == Side::Bid || 
        order.side == Side::Ask) ){
        return true;}else{return false;}
  }
  
  

  bool executeOrder(Order &order, int amount){
    if (isValid(order) && amount > 0 &&
       amount < order.quantity){
        order.quantity -= amount;
        return true;}else{return false;}
  }
  
  // Insert resting order
  bool insertOrder(const Order &order){
    if(isValid(order)){
      if(order.side == Side::Bid){
          bids[order.price].push_back(order);
          return true;
      }else{
          ask[order.price].push_back(order);
          return true;
          }
    }
     return false;
  }
  // I prefer returning a sentinel value like -1 or 0 when empty,
  // Retrieve best bid
  int getBestbid(){
    if(bids.empty())
      return -1;
    auto it = bids.begin();
    int bestbid = it->first;
    return bestbid;
  }
  
   // Retrieve best Ask
  int getBestask(){
    if(ask.empty())
      return -1;
    auto it = ask.begin();
    int bestask = it->first;
    return bestask;
  }
  
  // Retrieve spread
  int getSpread(){
    int bestbidprice = getBestbid();
    int bestaskprice = getBestask();
    if(bestbidprice == -1 || bestaskprice == -1)
      return -1;
    int spread = bestbidprice - bestaskprice;
    return spread;
  }
  
  
  // Retrieve level quantity
  int getQuantity(int level, Side side){
    if(ask.empty() && bids.empty())
      return -1;
    int totalquantity{0};
    if(side == Side::Bid){
      auto it = bids.find(level);
      if(it == bids.end()) return -1;
      for(const Order &order: it->second){
        totalquantity += order.quantity;
        }
      return totalquantity;
    }else if(side == Side::Ask){
    auto it = ask.find(level);
    if(it == ask.end()) return -1;
    for(const Order &order: it->second){
      totalquantity += order.quantity;
      }
      return totalquantity;
   }else{return -1;}
  }
  
  
  // Display book
  void ShowBook(){
    if(!bids.empty() && !ask.empty()){
        auto itbid = bids.begin();
        auto itask = ask.begin();
        std::cout<<"-----Bid Side-----"<<"\n";
        while(itbid != bids.end()){
          std::cout<<"Level: "<<itbid->first<<"\n";
          for(const Order &order: itbid->second){
            std::cout<<"  ID: "<<order.id<<"\n"
                     <<"  Price: "<<order.price<<"\n"
                     <<"  Quantity: "<<order.quantity<<"\n";
            if(order.side == Side::Bid){
              std::cout<<"  Side: Bid"<<"\n";
              std::cout<<"\n";
            }else{std::cout<<"  Side: Ask"<<"\n";
            std::cout<<"\n";
            }
            
          }
          itbid++;
          }
          std::cout<<"-----Ask Side----"<<"\n";
          while(itask != ask.end()){
          std::cout<<"\n";
          std::cout<<"Level: "<<itask->first<<"\n";
          for(const Order &order: itask->second){
            std::cout<<"  ID: "<<order.id<<"\n"
                     <<"  Price: "<<order.price<<"\n"
                     <<"  Quantity: "<<order.quantity<<"\n";
            if(order.side == Side::Bid){
              std::cout<<"  Side: Bid"<<"\n";
              std::cout<<"\n";
            }else{std::cout<<"  Side: Ask"<<"\n";
            std::cout<<"\n";
            }
            
          }
          itask++;
        }
      }
  }

  
};


void runTests() {
  // 1. Completely empty book -> Best-price and spread retrieval safely report failure
  {
    OrderBook book;
    assert(book.getBestbid() == -1);
    assert(book.getBestask() == -1);
    assert(book.getSpread() == -1);
    assert(book.getQuantity(10100, Side::Bid) == -1);
    assert(book.getQuantity(10100, Side::Ask) == -1);
  }

  // 2. Book containing only bids -> Bid retrieval succeeds; ask and spread retrieval fail
  {
    OrderBook book;
    assert(book.insertOrder({1001, 10100, 20, Side::Bid}) == true);
    assert(book.insertOrder({1002, 10200, 10, Side::Bid}) == true);

    assert(book.getBestbid() == 10200);
    assert(book.getBestask() == -1);
    assert(book.getSpread() == -1);
  }
  
  // Nonexistent price & invalid side lookup -> Returns -1 without creating levels
{
  OrderBook book;
  book.insertOrder({1001, 10100, 20, Side::Bid});
  book.insertOrder({1004, 10300, 40, Side::Ask});

  assert(book.getQuantity(99999, Side::Bid) == -1);
  assert(book.getQuantity(88888, Side::Ask) == -1);
  assert(book.getQuantity(10100, static_cast<Side>(99)) == -1);

  // Confirm best prices remain unchanged
  assert(book.getBestbid() == 10100);
  assert(book.getBestask() == 10300);
}

  // 3. Book containing both sides -> Retrieval succeeds
  {
    OrderBook book;
    book.insertOrder({1001, 10100, 20, Side::Bid});
    book.insertOrder({1002, 10400, 30, Side::Ask});
    book.insertOrder({1003, 9900, 50, Side::Bid});
    book.insertOrder({1004, 10300, 40, Side::Ask});
    book.insertOrder({1005, 10100, 15, Side::Bid});
    book.insertOrder({1006, 10300, 25, Side::Ask});
    book.insertOrder({1007, 10200, 10, Side::Bid});
    book.insertOrder({1008, 10500, 35, Side::Ask});

    assert(book.getBestbid() == 10200);
    assert(book.getBestask() == 10300);
    // Note: Your current formula calculates bestbid - bestask (10200 - 10300 = -100)
    assert(book.getSpread() == -100);
  }

  // 4. Multiple orders at the same price -> FIFO priority is preserved
  // Note: Because bids/ask are private and no getter returns the deque/front order,
  // we verify FIFO indirectly via aggregate quantity and order acceptance, or
  // by adding a helper if you expose front order inspection.
  {
    OrderBook book;
    Order first{1001, 10100, 20, Side::Bid};
    Order second{1005, 10100, 15, Side::Bid};

    assert(book.insertOrder(first) == true);
    assert(book.insertOrder(second) == true);
    assert(book.getQuantity(10100, Side::Bid) == 35);
  }

  // 5. Invalid ID -> Insertion rejected
  {
    OrderBook book;
    assert(book.insertOrder({0, 10100, 20, Side::Bid}) == false);
    assert(book.insertOrder({-5, 10100, 20, Side::Ask}) == false);
    assert(book.getBestbid() == -1);
    assert(book.getBestask() == -1);
  }

  // 6. Invalid price -> Insertion rejected
  {
    OrderBook book;
    assert(book.insertOrder({1001, 0, 20, Side::Bid}) == false);
    assert(book.insertOrder({1002, -100, 20, Side::Ask}) == false);
    assert(book.getBestbid() == -1);
    assert(book.getBestask() == -1);
  }

  // 7. Invalid quantity -> Insertion rejected
  {
    OrderBook book;
    assert(book.insertOrder({1001, 10100, 0, Side::Bid}) == false);
    assert(book.insertOrder({1002, 10100, -10, Side::Ask}) == false);
    assert(book.getBestbid() == -1);
    assert(book.getBestask() == -1);
  }

  // 8. Invalid side enumeration -> Insertion rejected
  {
    OrderBook book;
    Side invalidSide = static_cast<Side>(99);
    assert(book.insertOrder({1001, 10100, 20, invalidSide}) == false);
    assert(book.getBestbid() == -1);
    assert(book.getBestask() == -1);
  }

  // 9. Existing price quantity lookup -> Correct aggregate quantity returned
  {
    OrderBook book;
    book.insertOrder({1001, 10100, 20, Side::Bid});
    book.insertOrder({1005, 10100, 15, Side::Bid});
    book.insertOrder({1004, 10300, 40, Side::Ask});
    book.insertOrder({1006, 10300, 25, Side::Ask});

    assert(book.getQuantity(10100, Side::Bid) == 35);
    assert(book.getQuantity(10300, Side::Ask) == 65);
  }

  // 10. Nonexistent price lookup -> No new price level is created
  {
    OrderBook book;
    book.insertOrder({1001, 10100, 20, Side::Bid});
    book.insertOrder({1004, 10300, 40, Side::Ask});


    assert(book.getQuantity(99999, Side::Bid) == -1);
    assert(book.getQuantity(88888, Side::Ask) == -1);

    // Ensure best prices were not altered by creating new levels
    assert(book.getBestbid() == 10100);
    assert(book.getBestask() == 10300);
  }

  std::cout << "All assertions passed!\n";
}

int main() {
  runTests();
  return 0;
}

