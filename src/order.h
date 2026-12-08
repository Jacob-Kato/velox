#pragma once
#include <chrono>
#include <cstdint>
enum sides {
  bid,
  ask,
};

struct order {
  int id;
  int shares;
  double price;
  std::chrono::steady_clock time;
  sides side;
};
