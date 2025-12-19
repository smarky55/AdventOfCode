#pragma once
#include "Solution.h"
#include "common.h"

#include <queue>

class Day11 : public Solution<Day11, 11> {
 public:
  struct Monkey {
    using ItemT = long long;
    Monkey() = default;
    Monkey(
        std::initializer_list<ItemT> items,
        std::function<ItemT(ItemT)> operation,
        int divisor,
        int trueMonkey,
        int falseMonkey);
    std::queue<ItemT> items;
    std::function<ItemT(ItemT)> operation;
    int divisor;
    int trueMonkey;
    int falseMonkey;
    ItemT inspections = 0;

    bool test(ItemT item) {
      return item % divisor == 0;
    }
  };
  using DataT = std::vector<Monkey>;

  static DataT parseInput(const std::string& input);
  static int runPart1(const DataT& data);
  static Day11::Monkey::ItemT runPart2(const DataT& data);
};
