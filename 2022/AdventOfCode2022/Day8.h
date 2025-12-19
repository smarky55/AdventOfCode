#pragma once
#include "Solution.h"
#include "common.h"

class Day8 : public Solution<Day8, 8> {
 public:
  struct Thicket {
    size_t width = 0;
    size_t height = 0;
    std::vector<int> trees;
  };
  using DataT = Thicket;

  static DataT parseInput(const std::string& input);
  static int runPart1(const DataT& data);
  static int runPart2(const DataT& data);
};
