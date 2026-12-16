# include <iostream>
# include <cassert>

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
	order.quantity > 0 && (order.side == 
	Side::Bid || order.side == Side::Ask)){return true;}
	else
		return false;
}

bool executeOrder(Order& order, int executequantity){
	if(isValidOrder(order) && executequantity > 0
	&& executequantity <= order.quantity ){
		order.quantity -= executequantity;
		return true;
	}else
		return false;
}

void testIsvalidOrder(){
	Order o1{1,10525,20,Side::Ask};
	Order o2{1,10525,20,Side::Bid};
	Order o3{0,10525,20,Side::Ask};
	Order o4{2,-100,20,Side::Ask};
	Order o5{3,10525,0,Side::Ask};
	Order o6{4,10525,-10,Side::Ask};
	Order o7{5,0,20,Side::Ask};
	Order o8{6,10525,20,static_cast<Side>(7)};
	std::cout<<isValidOrder(o1)<<"\n";
	std::cout<<isValidOrder(o2)<<"\n";
	std::cout<<isValidOrder(o3)<<"\n";
	std::cout<<isValidOrder(o4)<<"\n";
	std::cout<<isValidOrder(o5)<<"\n";
	std::cout<<isValidOrder(o6)<<"\n";
	std::cout<<isValidOrder(o8)<<"\n";
}
void testExecuteOrder(){
	Order item{67,2,20,Side::Ask};
	Order item1 = item;
	std::cout<<executeOrder(item1,7)<<"\n";
	std::cout<<"remainder: "<<item1.quantity;
	Order item2 = item;
	std::cout<<executeOrder(item2,20)<<"\n";
	std::cout<<"remainder: "<<item2.quantity;
	Order item3 = item;
	std::cout<<executeOrder(item3,21)<<"\n";
	std::cout<<"remainder: "<<item3.quantity;
	Order item4 = item;
	std::cout<<executeOrder(item4,0)<<"\n";
	std::cout<<"remainder: "<<item4.quantity;
	Order item5 = item;
	std::cout<<executeOrder(item5,-5)<<"\n";
	std::cout<<"remainder: "<<item5.quantity;
	Order item6 = item;
	item6.quantity = 1;
	std::cout<<executeOrder(item6,1)<<"\n";
	std::cout<<"remainder: "<<item6.quantity;
	Order item7 = item;
	item7.quantity = 0;
	std::cout<<executeOrder(item7,1)<<"\n";
	std::cout<<"remainder: "<<item7.quantity;
	Order item8 = item;
	item8.quantity = 100;
	std::cout<<executeOrder(item8,99)<<"\n";
	std::cout<<"remainder: "<<item8.quantity;
}

void challenge(){
	Order o1{1,2,20,Side::Ask};
	bool test1 = executeOrder(o1,8);
	assert(test1);
	assert(o1.quantity == 12);
	bool test2 = executeOrder(o1,15);
	assert(!test2);
	assert(o1.quantity == 12);
	bool test3 = executeOrder(o1,5);
	assert(test3);
	assert(o1.quantity ==  7);
	bool test4 = executeOrder(o1,7);
	assert(test4);
	assert(o1.quantity == 0);
	bool test5 = executeOrder(o1,1);
	assert(!test5);
	assert(o1.quantity == 0);
}


int main(){
        testIsvalidOrder();
        testExecuteOrder();
	challenge();
	return 0;
}
