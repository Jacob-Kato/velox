#include <cassert>
#include <iostream>
#include <map>
#include <deque>
#include <optional>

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
  
  bool isValidBook() const {
    for (const auto& [priceLevel, orders] : bids) {
        if (orders.empty()) {
            return false;
        }
        for (const auto& order : orders) {
            if (!isValid(order) || order.price != priceLevel || order.side != Side::Bid) {
                return false;
            }
        }
    }

    for (const auto& [priceLevel, orders] : asks) {
        if (orders.empty()) {
            return false;
        }
        for (const auto& order : orders) {
            if (!isValid(order) || order.price != priceLevel || order.side != Side::Ask) {
                return false;
          }
        }
      }
    return true;
  }

  std::optional<int> getBestBid() const {
    if (!isValidBook() || bids.empty()) {
        return std::nullopt;
    }
    return bids.begin()->first;
  }
  std::optional<int> getBestAsk() const {
    if (!isValidBook() || asks.empty()) {
        return std::nullopt;
    }
    return bids.begin()->first;
  }
  
  std::optional<int> getSpread() const{
    int bestBid = getBestBid();
    if(bestBid == std::nullopt){
      return std::nullopt;
    }
    int bestAsk = getBestAsk();
    if(bestAsk == std::nullopt){
      return std::nullopt;
    }
    return bestAsk - bestBid;
  }
  
  std::optional<std::uint64_t> getQuantity(int level, Side side) const{
    if(side !=  Side::bid && side != Side::ask){
      return std::nullopt;
    }
    
    const auto & book = (side == Side::bid) ? bids : asks;
    const auto it = book.find(level);
    if(it == book.end() || it->second.empty()){
      return std::nullopt;
    }
    std::uint64_t quantity = 0;
    for(const auto &order:it->second){
      quantity += static_cast<std::uint64_t>(order.quantity);
    }
    return quantity;
  }
  
  
};
