#include <map>
#include <iostream>

int main (){
  std::map<int, int> levels;
  levels[10500] = 20;
  levels[10100] = 15;
  levels[10700] = 30;
  levels[10300] = 10;
  levels[10200] = 50;
  auto it = levels.begin();
  std::cout<<it->first;
  return 0;
}
  
