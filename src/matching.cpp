#include <iostream>
#include <cassert>

enum class Side{bid,ask};

struct Order {
  int id;
  int price;
  int quantity;
  Side side
};

bool isValid(const Order &order){
  if(order.id > 0 && order.price > 0
    && order.quantity > 0 && (order.side
      == Side::bid || order.side == Side::ask))
      {return true;}else{false}
}

bool matchingOrder(const Order &order, const Order &resting){
  if(!isValid(order) || order.side == resting.side){
    return false;
  }
  if(order.side == Side::bid){
    return order.price >= resting.price;
  } else if(order.side == Side::ask){
    return order.price <= resting.price
  }
  return false;
}
void test(){
  {
  Order incoming{1,10200,10,Side::bid};
  Order resting{2,10100,10,Side::ask};
  bool test1 = matchingOrder(incoming,resting);
  assert(test);
  }
  std::cout<<"Valid"<<"\n";
}

int main(){
  test();
  return 0;
}
