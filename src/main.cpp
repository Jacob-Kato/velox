#include <deque>
#include <iostream>
#include <cassert>
int main (){
std::deque<int> Orders;

Orders.push_back(1001);
Orders.push_back(1002);
Orders.push_back(1003);
Orders.push_back(1004);
Orders.push_back(1005);
for(const auto& ids:Orders){
  std::cout<< ids<<"\n";}
int size = Orders.size();
assert(size == 5);
  
int oldest = Orders.front();
int neworder = Orders.back();
std::cout<<"old Order: "<<oldest<<"\n";
std::cout<<"New Order: "<<neworder<<"\n";
assert(oldest == 1001);
assert(neworder == 1005);

Orders.pop_front();
Orders.pop_front();
int neworld = Orders.front();
int size2 = Orders.size();
assert(neworld == 1003);
assert(size2 == 3);

Orders.push_back(1006);
Orders.push_back(1007);
int size3 = Orders.size();
int neworder1 = Orders.front();
int oldorder1 = Orders.back();
assert(size3 == 5);
assert(neworder1 == 1003);
assert(oldorder1 == 1007);
std::cout<<"New Order"<<"\n";
for(const auto& ids:Orders){
  std::cout<< ids<<"\n";}
while(!Orders.empty()){
Orders.pop_front();}
return 0;
}

