#include <iostream>
#include <cassert>
#include <map>
#include <deque>
#include <functional>

enum class Side {Bid,Ask};

struct Order {
  int id;
  int price;
  int quantity;
  Side side;
  };
  
bool validOrder(const Order &order){
  if(order.id > 0 && order.price > 0 &&
    order.quantity > 0 && (order.side ==
    Side::Bid || order.side == Side::Ask))
    {return true;}
  else
    {return false;}
}

bool executeOrder(Order &order, int executquantity){
  if(validOrder(order) && executquantity > 0 &&
  executquantity <= order.quantity){
  order.quantity -= executquantity;
  return true;
  }else{return false;}
}

void showLevels(std::map<int, std::deque<Order>,std::greater<int>> &levels){
  if(!levels.empty()){
  auto pricelevel = levels.begin();
  while(pricelevel != levels.end()){
    std::cout<<"Price Level: "<< pricelevel->first<<"\n";
    for (auto orders: pricelevel->second){
      std::cout<<" ID: "<< orders.id<<"\n"
               <<" Price: "<< orders.price<<"\n"
               <<" Quantity: "<< orders.quantity<<"\n";
      if(orders.side == Side::Bid){
        std::cout<<" Side: Bid"<<"\n";}
        else{std::cout<<" Side: Ask"<<"\n";}
      std::cout<<"\n";
      }
      pricelevel++;
    }
  }
}

void autoInsert(const Order & order,std::map<int, std::deque<Order>, std::greater<int>> &levels){
  if(levels.empty()){
    levels[order.price].push_back(order);}
  else{
    auto it = levels.find(order.price);
    if (it != levels.end()){
      it->second.push_back(order);}
    else{levels[order.price].push_back(order);}
  }
}

int main(){
  std::map<int, std::deque<Order>,std::greater<int>> levels;
  Order o1{1001, 10100, 20, Side::Bid};
  Order o2{1002, 9900, 50, Side::Bid};
  Order o3{1003, 10100, 30, Side::Bid};
  Order o4{1004, 10200, 15, Side::Bid};
  Order o5{1005, 9900, 40, Side::Bid};
  Order o6{1006, 10000, 25, Side::Bid};
  Order o7{1007, 10200, 10, Side::Bid};
  
  autoInsert(o1,levels);
  autoInsert(o2,levels);
  autoInsert(o3,levels);
  autoInsert(o4,levels);
  autoInsert(o5,levels);
  autoInsert(o6,levels);
  autoInsert(o7,levels);
  showLevels(levels);
  std::cout<<"\n";
  // 	Retrieve the best bid price
  auto it = levels.begin();
  int bestbidprice = it->first;
  std::cout<<"Best Bid Price: "<< bestbidprice<<"\n";
  assert(bestbidprice == 10200);
  //	Retrieve the highest-priority individual order.
  std::cout<<"\n";
  std::cout<<"Best Order"<<"\n";
  Order bestOrder = it->second.front();
  std::cout<<"ID: "<< bestOrder.id<<"\n"
           <<"Price: "<< bestOrder.price<<"\n"
           <<"Quantity: "<< bestOrder.quantity<<"\n"
           <<"Side: Bid"<<"\n";
  assert(bestOrder.id == 1004);
  assert(bestOrder.price == 10200);
  assert(bestOrder.quantity == 15);
  std::cout<<"\n";
  //	Execute 5 shares against that order using a reference.
  bool isValid = executeOrder(bestOrder, 5);
  assert(isValid);
  assert(bestOrder.quantity == 10); // 	Verify that the actual stored order changed.
  
  //	Completely execute and remove that order.
  bool isValid1 = executeOrder(bestOrder, 10);
  assert(isValid);
  assert(bestOrder.quantity == 0);
  it->second.pop_front();
  showLevels(levels);
//Verify the next order at the same price receives priority.
  auto nextbestOrder = it->second;
  std::cont<<"Id:"<< nextbestOrder.id;
  
  
  return 0;}
