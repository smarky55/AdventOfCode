#pragma once

#include "Solution.h"
#include "common.h"

struct Day4 : public Solution<Day4, 4> {
  struct Pair {
    std::vector<int> first;
    std::vector<int> second;
  };
  using DataT = std::vector<Pair>;

  static DataT parseInput(const std::string& input);
  static int runPart1(const DataT& data);
  static int runPart2(const DataT& data);
};
