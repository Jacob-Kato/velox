#include <map>
#include <iostream>
struct Descending{
  bool operator()(int a, int b) const{return a > b;}
};


int main(){
  std::map<int,int,std::less<int>>Ask;
  std::map<int,int,Descending>Bid; 
  Ask[10500] = 25;
  Ask[10300] = 40;
  Ask[10600] = 10;
  Ask[10400] = 15;
  
  Bid[9800] = 20;
  Bid[10100] = 15;
  Bid[9900] = 30;
  Bid[10000] = 50;
  auto it = Ask.begin();
  auto it2 = Bid.begin();
  std::cout<<"BIDS"<<"\n";
  std::cout<<"Best Bid: "<<it2->first<<" : "<<it2->second<<"\n";
  int spread = it->first - it2->first;
  assert(spread == 200);
  std::cout<<"Spread: "<<spread<<"\n";
  while(it2 != Bid.end()){
    std::cout<<it2->first<<" : "<<it2->second<<"\n";
    it2++;
  }
  std::cout<<"\n";
  std::cout<<"ASK"<<"\n";
  std::cout<<"Best Ask: "<<it->first<<" : "<<it->second<<"\n";
  while(it != Ask.end()){
    std::cout<<it->first<<" : "<<it->second<<"\n";
    it++;
  }
  auto bid = Bid.begin();
  auto ask = Ask.begin();
  std::cout<<"\n";
  Bid.erase(bid->first);
  Ask.erase(ask->first);
  bool checkifbiderase = Bid.find(bid->first);
  bool checkifaskerase = Ask.find(ask->first);
  assert(checkifbiderase == Bid.end() && checkifaskerase ==  Ask.end());
  auto it3 = Ask.begin();
  auto it4 = Bid.begin();
  
  std::cout<<"New Bid"<<"\n";
  std::cout<<"New Best Bid: "<<it4->first<<" : "<<it4->second<<"\n";
  int spread2 = it3->first - it4->first;
  assert(spread2 == 400);
  std::cout<<"Spread: "<<spread2<<"\n";
  while(it4 != Bid.end()){
    std::cout<<it4->first<<" : "<<it4->second<<"\n";
    it4++;
  }
  std::cout<<"\n";
  std::cout<<"New ASK"<<"\n";
  std::cout<<"New Best Ask: "<<it3->first<<" : "<<it3->second<<"\n";
  while(it3 != Ask.end()){
  std::cout<<it3->first<<" : "<<it3->second<<"\n";
  it3++;
  }
return 0;  
}
