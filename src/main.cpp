#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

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
	if(cent >= 10)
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

bool executeOrder(Order &order, int executionquantity){
	if(validOrder(order) && executionquantity > 0 && 
	executionquantity < order.quantity ){order.quantity
	-= executionquantity; return true;}else{return false;}
		
}
std::string captureCentDisplay(int price) {
    std::stringstream buffer;
    std::streambuf *old = std::cout.rdbuf(buffer.rdbuf());
    centDisplay(price);
    std::cout.rdbuf(old);
    return buffer.str();
}


void testValidSubmissions() {
    Order validBid(1, 10050, 100, Side::Bid);
    Order validAsk(2, 10100, 50, Side::Ask);

    assert(validOrder(validBid) == true);
    assert(validOrder(validAsk) == true);
}

void testInvalidOrderProperties() {
    // Invalid IDs
    assert(validOrder(Order(0, 1000, 10, Side::Bid)) == false);
    assert(validOrder(Order(-5, 1000, 10, Side::Bid)) == false);

    // Invalid Prices
    assert(validOrder(Order(1, 0, 10, Side::Bid)) == false);
    assert(validOrder(Order(1, -100, 10, Side::Ask)) == false);

    // Invalid Quantities
    assert(validOrder(Order(1, 1000, 0, Side::Bid)) == false);
    assert(validOrder(Order(1, 1000, -10, Side::Ask)) == false);
}

void testInvalidEnumerationValues() {
    // Force an out-of-range enum value via static_cast
    Side invalidSide = static_cast<Side>(99);
    Order badEnumOrder(1, 1000, 10, invalidSide);

    assert(validOrder(badEnumOrder) == false);
}

void testPartialFills() {
    Order order(10, 5000, 100, Side::Bid);
    int execQty = 40;

    bool result = executeOrder(order, execQty);

    assert(result == true);
    assert(order.quantity == 60);
    // Note: Check whether execQty is expected to drop to 0 on a full fill of the incoming request
}

void testCompleteFills() {
    Order order(11, 5000, 100, Side::Ask);
    int execQty = 100;

    bool result = executeOrder(order, execQty);

    assert(result == true);
    assert(order.quantity == 0);
}

void testExcessiveExecutionQuantities() {
    Order order(12, 100, 100, Side::Bid);

    bool result = executeOrder(order, 150);
    assert(result == false);
    assert(order.quantity == 100);   // should not change
    
    
    Order order1(13, 100, 100, Side::Bid);

    bool result1 = executeOrder(order1, 0);
    assert(result1 == false);
    assert(order1.quantity == 100);   // should not change
    
    Order order2(14, 100, 100, Side::Bid);

    bool result2 = executeOrder(order2, -10);
    assert(result2 == false);
    assert(order2.quantity == 100);   // should not change
    
    Order order3(15, 0, 100, Side::Bid);

    bool result3 = executeOrder(order3, 10);
    assert(result3 == false);
    assert(order3.quantity == 0);   // should not change
}

void testNegativeAndZeroExecutionRequests() {
    Order order(13, 5000, 100, Side::Ask);

    int zeroExec = 0;
    assert(executeOrder(order, zeroExec) == false);
    assert(order.quantity == 100);

    int negExec = -25;
    assert(executeOrder(order, negExec) == false);
    assert(order.quantity == 100);
    assert(negExec == -25);
}

void testExecutionAgainstCompletedOrders() {
    Order order(14, 5000, 50, Side::Bid);
    int firstExec = 50;
    assert(executeOrder(order, firstExec) == true);
    assert(order.quantity == 0);

    // Order is now completed (quantity == 0), subsequent executions must fail
    int secondExec = 10;
    assert(executeOrder(order, secondExec) == false);
    assert(order.quantity == 0);
    assert(secondExec == 10);
}

void testIndependentObjectCopies() {
    Order original(15, 2500, 100, Side::Bid);
    Order copy = original; // Copy construction

    int execQty = 30;
    assert(executeOrder(copy, execQty) == true);

    // Modifying copy must not affect original
    assert(copy.quantity == 70);
    assert(original.quantity == 100);
}

void testSequentialStateTransitions() {
    Order order(16, 7500, 100, Side::Ask);
    bool result = validOrder(order);
    assert( result == true);

    // Step 1: Partial fill (100 -> 70)
    int q1 = 30;
    bool result1 = executeOrder(order, q1);
    assert(result1 == true);
    assert(order.quantity == 70);
    bool result2 = validOrder(order);
    assert(result2 == true);

    // Step 2: Partial fill (70 -> 20)
    int q2 = 50;
    bool result3 = executeOrder(order, q2);
    assert( result3 == true);
    assert(order.quantity == 20);
    bool result4 = validOrder(order);
    assert( result4 == true);

    // Step 3: Final fill (20 -> 0)
    int q3 = 20;
    bool result5 = executeOrder(order, q3);
    assert( result5 == true);
    assert(order.quantity == 0);
    bool result6 = validOrder(order);
    assert( result6 == false); // No longer active/valid once quantity hits 0
}

void testPreservationOfOrderInvariants() {
    Order order(42, 12345, 100, Side::Bid);
    int execQty = 60;

    executeOrder(order, execQty);

    // Const members must remain unchanged after execution
    assert(order.id == 42);
    assert(order.price == 12345);
    assert(order.side == Side::Bid);
}

void testFixedPointPriceFormatting() {
    assert(captureCentDisplay(1005) == "10.05\n");
    assert(captureCentDisplay(1000) == "10.00\n");
    assert(captureCentDisplay(1099) == "10.99\n");
    assert(captureCentDisplay(5) == "0.05\n");
    assert(captureCentDisplay(1010) == "10.10\n"); // Will catch `cent > 10` vs `cent >= 10`
}

int main() {
    testValidSubmissions();
    testInvalidOrderProperties();
    testInvalidEnumerationValues();
    testPartialFills();
    testCompleteFills();
    testExcessiveExecutionQuantities();
    testNegativeAndZeroExecutionRequests();
    testExecutionAgainstCompletedOrders();
    testIndependentObjectCopies();
    testSequentialStateTransitions();
    testPreservationOfOrderInvariants();
    testFixedPointPriceFormatting();

    std::cout << "All assertions passed!\n";
    return 0;
}

