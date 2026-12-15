# include <iostream>
# include <climits>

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
// for price i am unsure because you should be able to sell or  buy share for 0 dollers
	if(order.id > 0 && order.price > 0 &&
	  order.quantity > 0 && order.price <= INT_MAX){return true;}
	else
		return false;
}

bool executeOrder(Order& order, int executequantity){
	if(isValidOrder(order) && executequantity > 0
	&& executequantity <= order.quantity ){
		int remaining  = order.quantity - executequantity;
		std::cout<<"remaining: "<<remaining<<" ";
		return true;
	}else
		return false;
}


int main(){

	Order o67{67,2,20,Side::Bid};
	std::cout<<"7: "<< executeOrder(o67,7)<<"\n";
	std::cout<<"20: "<< executeOrder(o67,20)<<"\n";
	std::cout<<"21: "<< executeOrder(o67,21)<<"\n";
	std::cout<<"0: "<< executeOrder(o67,0)<<"\n";
	std::cout<<"-5: "<< executeOrder(o67,-5)<<"\n";

	std::cout<<"test Orders"<<"\n";
	Order o1{1,10525,20,Side::Bid};
	Order o2{0,10525,20,Side::Bid};
	Order o3{2,-100,20,Side::Bid};
	Order o4{3,10525,0,Side::Bid};
	Order o5{4,10525,-10,Side::Bid};
	Order o6{5,0,20,Side::Bid};
	std::cout<<isValidOrder(o1)<<"\n";
	std::cout<<isValidOrder(o2)<<"\n";
	std::cout<<isValidOrder(o3)<<"\n";
	std::cout<<isValidOrder(o4)<<"\n";
	std::cout<<isValidOrder(o5)<<"\n";
	std::cout<<isValidOrder(o6)<<"\n";
	return 0;
}
