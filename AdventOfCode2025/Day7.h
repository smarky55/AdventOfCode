#pragma once
#include "Solution.h"

enum class CellType { source, beam, splitter, empty };
struct Cell {
  CellType type;
  uint64_t timelines = 0;
};
struct Grid {
  int64_t width;
  int64_t height;
  std::vector<Cell> cells;
};

class Day7 : public Solution<Day7, 7> {
 public:
  using DataT = Grid;

  static DataT parseInput(const std::string& input);
  static uint64_t runPart1(const DataT& input);
  static uint64_t runPart2(const DataT& input);
};
