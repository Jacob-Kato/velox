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
      for(const Order &order: it->second){
        totalquantity += order.quantity;
        }
      return totalquantity;
    }else{
    auto it = ask.find(level);
    for(const Order &order: it->second){
      totalquantity += order.quantity;
      }
      return totalquantity;
   }
  }
  
  
  // Display book
  void ShowBook(){
    if(!bids.empty() && !ask.empty()){
        auto itbid = bids.begin();
        auto itask = ask.begin();
        while(itbid != bids.end() && itask != ask.end()){
          std::cout<<"Bid Side"<<"\n";
          std::cout<<"Level: "<<itbid-first;
          for(const Order &order: itbid->second){
            std::cout<<"  ID: "<<order.id<<"\n"
                     <<"  Price: "<<order.price<<"\n"
                     <<"  Quantity: "<<order.quantity<<"\n";
            if(order.side == Side::Bid){
              std::cout<<"  Side: Bid"<<"\n";
            }else{std::cout<<"  Side: Ask"<<"\n";}
            
          }
          std::cout<<"------------------------"<<"\n";
          std::cout<<"Ask Side"<<"\n";
          std::cout<<"Level: "<<itask-first;
          for(const Order &order: itask->second){
            std::cout<<"  ID: "<<order.id<<"\n"
                     <<"  Price: "<<order.price<<"\n"
                     <<"  Quantity: "<<order.quantity<<"\n";
            if(order.side == Side::Bid){
              std::cout<<"  Side: Bid"<<"\n";
            }else{std::cout<<"  Side: Ask"<<"\n";}
            
          }
          itbid++;
          itask++;
        }
      }
  }

  
};


int main(){
OrderBook orderbook;
Order o1{1001,10100,20, Side::Bid};
Order o2{1002,10400,30, Side::Ask};
Order o3{1003,9900,50, Side::Bid};
Order o4{1004,10300,40, Side::Ask};
Order o5{1005,10100,15, Side::Bid};
Order o6{1006,10300,25, Side::Ask};
Order o7{1007,10200,10, Side::Bid};
Order o8{1008,10500,35, Side::Ask};

orderbook.insertOrder(o1);
return 0;
}
