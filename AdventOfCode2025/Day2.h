#pragma once
#include "Solution.h"
class Day2 : public Solution<Day2, 2> {
 public:
  struct IDRange {
    uint64_t start;
    uint64_t end;
  };
  using DataT = std::vector<IDRange>;

  static DataT parseInput(const std::string& input);
  static uint64_t runPart1(const DataT& input);
  static uint64_t runPart2(const DataT& input);
};
