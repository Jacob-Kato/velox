# include <iostream>
# include <cassert>

enum class Side{Bid,Ask};

struct Order{
	const int id;
	const int price;
	int quantity;
	const Side side;
	Order(int id, int Price,
	int quantity, Side side): 
	id(id),price(Price),quantity(quantity),side(side){}
};

void centDisplay(const int &price){
	int dollar = price/100;
	int cent =  price%100;
	if(cent > 10)
		std::cout<<dollar<<"."<<cent<<"\n";
	else
		std::cout<<dollar<<".0"<<cent<<"\n";
}


void showOrder(const Order & order){
	std::cout<<"Order ID: "<<order.id<<"\n"
		 <<"Order Price: ";
		 centDisplay(order.price);
		 std::cout<<"Order Quantity: "<<order.quantity<<"\n";
	if(order.side == Side::Bid)
		std::cout<<"Order Side: Bid"<<"\n";
	else
		std::cout<<"Order Side: Ask"<<"\n";
}

bool validOrder(const Order &order){
	if(order.price > 0 && order.id 
	> 0 && order.quantity > 0 && 
	(order.side == Side::Bid || 
	order.side == Side::Ask)){return true;}
	else{return false;}
}

bool executeOrder(Order &order, int &executionquantity){
	if(validOrder(order) && executionquantity > 0 )
		if(executionquantity < order.quantity)
			executionquantity -= order.quantity;
			order.quantity = 0;
			return true;
		else
			order.quantity -= executionquantity;
			return true;
	else return false;
}

int main(){
	Order o1(1,10245,50,Side::Bid);
	showOrder(o1);
	executeOrder(o1,60);
	showOrder(o1);

}
