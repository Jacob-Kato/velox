#include <cassert>
#include <iostream>
#include <map>
#include <deque>
#include <optional>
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




class OrderBook{
  BidBook bids;
  AskBook asks;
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

