#pragma once
#include "Solution.h"
class Day2 : public Solution<Day2, 2> {
 public:
  enum class Hand { Rock, Paper, Scissors };

  struct Strategy {
    Hand opponent{};
    Hand me{};
  };
  using DataT = std::vector<Strategy>;

  static DataT parseInput(const std::string& input);
  static int runPart1(const DataT& data);
  static int runPart2(const DataT& data);
};
