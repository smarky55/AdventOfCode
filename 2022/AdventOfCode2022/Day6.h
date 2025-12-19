#pragma once
#include "Solution.h"
#include "common.h"

class Day6 : public Solution<Day6, 6> {
 public:
  using DataT = std::string;

  static DataT parseInput(const std::string& input);
  static int runPart1(const DataT& data);
  static int runPart2(const DataT& data);
};
