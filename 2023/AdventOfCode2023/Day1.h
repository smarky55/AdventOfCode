#pragma once

#include "Solution.h"

class Day1 : public Solution<Day1, 1> {
 public:
  using DataT = std::vector<std::string>;

  static DataT parseInput(const std::string& input);
  static int runPart1(const DataT& input);
  static int runPart2(const DataT& input);
};
