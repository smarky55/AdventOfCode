#pragma once
#include "Solution.h"
struct Point {
  int64_t x;
  int64_t y;
  int64_t z;
};

struct Input {
  std::vector<Point> points;
  uint64_t pairs = 0;
};
class Day8 : public Solution<Day8, 8> {
 public:
  
  using DataT = Input;

  static DataT parseInput(const std::string& input);
  static uint64_t runPart1(const DataT& input);
  static uint64_t runPart2(const DataT& input);
};
