
#include <iostream>
#include <cassert>
#include <deque>

enum class Side{Bid,Ask};

struct Order {
  int id;
  int price;
  int quantity;
  Side side;
  Order(int Id, int Price, int Quantity, Side Side) : 
  id(Id), price(Price), quantity(Quantity), side(Side){}
  };

bool validOrder(const Order &order){
      if(order.id > 0 && order.price > 0 &&
        order.quantity > 0 && (order.side 
        == Side::Bid || order.side == Side::Ask))
        {return true;}else{return false;}
    }
      
bool executOrder(Order &order, int executquantity){        
  if(validOrder(order) && executquantity > 0 && 
    executquantity <= order.quantity){
      order.quantity -= executquantity;
      return true;}
  else{
  return false;}
}
  
void showLevel(const std::deque<Order> &level){
  for(const auto &orders : level){
    std::cout<<"Id: "<< orders.id<<"\n";
    if(orders.side == Side::Bid){
      std::cout<<"Side: Bid"<<"\n";
    }else{
      std::cout<<"Side: Ask"<<"\n";}
    std::cout<<"Price: "<< orders.price<<"\n";
    std::cout<<"Quantity: "<< orders.quantity<<"\n";
    std::cout<<"\n";
    }
    std::cout<<"----------------------\n";
   
  }
  
int main(){
  std::deque<Order> orders;
  Order o1(1001,10100,20,Side::Bid);
  Order o2(1002,10100,50,Side::Bid);
  Order o3(1003,10100,30,Side::Bid);
  orders.push_back(o1);
  orders.push_back(o2);
  orders.push_back(o3);
  
  //	Execute 8 shares against the oldest order.
  showLevel(orders);
  assert(orders.size() == 3);
  auto &oldestOrder = orders.front();
  bool validexecutionorder = executOrder(oldestOrder, 8);
  assert(validexecutionorder);
  assert(oldestOrder.id == 1001 && oldestOrder.side == Side::Bid 
    && oldestOrder.price == 10100 && oldestOrder.quantity == 12);
  showLevel(orders);
  // Attempt to execute 15 shares against the oldest order.
   bool validexecutionorder2 = executOrder(oldestOrder, 15);
   assert(!validexecutionorder2);
   assert(oldestOrder.id == 1001 && oldestOrder.side == Side::Bid 
    && oldestOrder.price == 10100 && oldestOrder.quantity == 12);
  showLevel(orders);
  //Execute 12 shares against the oldest order.
  bool validexecutionorder3 = executOrder(oldestOrder, 12);
   assert(validexecutionorder3);
   assert(oldestOrder.id == 1001 && oldestOrder.side == Side::Bid 
    && oldestOrder.price == 10100 && oldestOrder.quantity == 0);
   orders.pop_front(); //Remove the completed order.
   assert(orders.size() == 2);
  showLevel(orders);
  //	Execute 25 shares against the new oldest order.
  auto &oldestOrder2 = orders.front();
  bool validexecutionorder4 = executOrder(oldestOrder2, 25);
   assert(validexecutionorder4);
   assert(oldestOrder2.id == 1002 && oldestOrder2.side == Side::Bid 
    && oldestOrder2.price == 10100 && oldestOrder2.quantity == 25);
  showLevel(orders);
  // 	Append order 1004, a bid for 40 shares at 10100.
  Order o4(1004,10100,40,Side::Bid);
  orders.push_back(o4); // Appended order at the back
  showLevel(orders);
  //Completely execute and remove the remaining orders in FIFO order.
  while(orders.size() != 0){
    auto &topOrder = orders.front();
    int zeroOutquntity = topOrder.quantity;
    executOrder(topOrder,zeroOutquntity);
    assert(topOrder.quantity == 0);
    orders.pop_front();
    showLevel(orders);
    }
// Verify that the deque is empty.
 assert(orders.size() == 0);
  
  return 0;}
