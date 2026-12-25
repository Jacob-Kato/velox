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
  
  
  int getBestbid(){
    auto it = bids.begin();
    int bestbid = it->first;
    return bestbid;
  }
  
  
  int getBestask(){
    auto it = ask.begin();
    int bestask = it->first;
    return bestask;
  }
  
  
  int getSpread(){
    int bestbidprice = getBestbid();
    int bestaskprice = getBestask();
    int spread = bestbidprice - bestaskprice;
    return spread;
  }
  
  
  
  int getQuantity(int level, Side side){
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
