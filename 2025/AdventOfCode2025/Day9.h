#pragma once
#include "Solution.h"

struct Coord {
  int64_t x;
  int64_t y;
};

class Day9 : public Solution<Day9, 9> {
public:
  using DataT = std::vector<Coord>;

  static DataT parseInput(const std::string& input);
  static uint64_t runPart1(const DataT& input);
  static uint64_t runPart2(const DataT& input);
};
