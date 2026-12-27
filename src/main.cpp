#include <cassert>
#include <iostream>
#include <map>
#include <deque>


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

class OrderBook{
  BidBook bids;
  AskBook asks;
  friend class bookTest;
public:
  OrderBook () = default;
  
  bool isVaildBook() const{
    if(!bids.empty()){
      auto itbids = bids.begin();
      for(const auto &[PriceLevel, orders]){
        if(orders.empty()){
          return false;
        }
        for(const auto &order:orders){
          if(!isValid(order)){
            return false;
          }
          if(order.price != PriceLevel){
            return false;
          }
          if(order.side != Side::bid){
            return false;
          }
        }
      }
    }
    
    if(!asks.empty()){
      auto itasks = asks.begin();
      for(const auto &[PriceLevel, orders]){
        if(orders.empty()){
          return false;
        }
        for(const auto & order: orders){
          if(!isValid(order)){
            return false;
          }
          if(order.price != PriceLevel){
            return false;
          }
          if(order.side != Side::ask){
            return false;
          }
        }
      }
    }
    return true;
  }
  
  
  
};
