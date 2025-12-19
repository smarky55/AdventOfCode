#pragma once
#include "Solution.h"

class Day3 : public Solution<Day3, 3>
{
public:
  using DataT = std::vector<std::string>;

  static DataT parseInput(const std::string& input);
  static uint64_t runPart1(const DataT& input);
  static uint64_t runPart2(const DataT& input);
};
