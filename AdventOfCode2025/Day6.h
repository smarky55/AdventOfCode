#pragma once
#include "Solution.h"
class Day6 : public Solution<Day6, 6> {
 public:
  struct Problem {
    enum Operator { Add, Multiply };
    std::vector<uint64_t> num;
    Operator op;
  };
  using DataT = std::string;

  static DataT parseInput(const std::string& input);
  static uint64_t runPart1(const DataT& input);
  static uint64_t runPart2(const DataT& input);
};
