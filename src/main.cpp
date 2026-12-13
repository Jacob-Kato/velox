#include <iostream>

// I am unsure why enum class over just enum my thought is readablity
enum class Side { Bid, Ask };

struct Order {
  int id;
  double price;
  Side side;
  int quantity;
};

int main() {
  Order order1{1, 105.25, Side::Bid, 20};
  Order order2{2, 106.50, Side::Ask, 15};
  Order order3{3, 105.25, Side::Bid, 20};
  std::cout << "Order ID: " << order1.id << "\n"
            << "Remaining quantity: " << order1.quantity << "\n"
            << "Limit price: " << order1.price << "\n";
  std::cout << "Order ID: " << order2.id << "\n"
            << "Remaining quantity: " << order2.quantity << "\n"
            << "Limit price: " << order2.price << "\n";
  std::cout << "Order ID: " << order3.id << "\n"
            << "Remaining quantity: " << order3.quantity << "\n"
            << "Limit price: " << order3.price << "\n";
  return 0;
}
