#include <map>
#include <iostream>
#include <cassert>

int main (){
  std::map<int, int> levels;
  levels[10500] = 20;
  levels[10100] = 15;
  levels[10700] = 30;
  levels[10300] = 10;
  levels[10200] = 50;
  auto it = levels.begin();
  while(it != levels.end()){
  std::cout<<it->first
          <<" : "<<it->second<<"\n";
  it++;
  }
  auto low = levels.begin();
  auto price103 = levels.find(10300);
  std::cout<<"Lowest Price: "<< low->first <<"\n";
  price103->second += 5;
  auto find104 = levels.find(10400);
  if(find104 == levels.end())
    std::cout<<"Could not find price price size still: "<<levels.size()<<"\n";
  else
    std::cout<<"found price"<<"\n";
  levels.erase(10100);
  auto newlow = levels.begin();
  std::cout<<"new low: "<< newlow->first<<"\n";
  assert(newlow->first == 10200);
  return 0;
}
  
