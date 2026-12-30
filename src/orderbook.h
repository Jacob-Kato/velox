#pragma once
#include <cassert>
#include <cstdint>
#include <deque>
#include <functional>
#include <iostream>
#include <map>
#include <optional>

enum class Side { bid, ask };

struct Order {
  int id;
  int price;
  int quantity;
  Side side;
};

using PriceLevel = std::deque<Order>;
using BidBook = std::map<int, PriceLevel, std::greater<int>>;
using AskBook = std::map<int, PriceLevel, std::less<int>>;

bool isValid(const Order &order);

bool executeOrder(Order &order, int amout);

class OrderBook {
  BidBook bids;
  AskBook asks;

public:
  OrderBook() = default;

  bool isValidBook() const;

  std::optional<int> getBestBid() const;

  std::optional<int> getBestAsk() const;

  std::optional<int> getSpread() const;

  std::optional<std::uint64_t> getQuantity(int level, Side side) const;

  bool insertOrder(const Order &order);

  void showBook() const;
};
