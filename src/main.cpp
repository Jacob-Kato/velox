# include <iostream>

enum class Side {
	Bid,
	Ask
};

struct Order{
	int id;
	int price;
	int quantity;
	Side side;
};

bool isValidOrder(const Order& order){
	if(order.id > 0 && order.price > 0 &&
	  order.quantity > 0 && (order.side == Side::Bid ||
	  order.side == Side::Ask )){return true;}
	else
		return false;
}

int main(){

	Order o1{-1,-2,-3,1};
	std::cout<<isValidOrder(o1);
	return 0;
}
