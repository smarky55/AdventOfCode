#pragma once
#include "Solution.h"

class Day5 : public Solution<Day5, 5> {
 public:
  struct Range {
    uint64_t start;
    uint64_t end;
  };

  struct Pantry {
    std::vector<Range> validRanges;
    std::vector<uint64_t> ingredients;
  };
  using DataT = Pantry;

  static DataT parseInput(const std::string& input);
  static uint64_t runPart1(const DataT& input);
  static uint64_t runPart2(const DataT& input);
};
