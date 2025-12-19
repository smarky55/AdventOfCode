#pragma once
#include <mdspan>
#include <mdspan>
#include <mdspan>
#include <mdspan>
#include <mdspan>
#include <mdspan>
#include <mdspan>
#include <mdspan>
#include <mdspan>

#include "Solution.h"

class Day4 : public Solution<Day4, 4> {
 public:
  struct Slot {
    bool occupied;
  };

  class Grid {
   public:
    std::vector<Slot> slots;
    int64_t width;
    int64_t height;

    Grid(const std::vector<Slot>& slots, int64_t width, int64_t height);

    [[nodiscard]] std::mdspan<const Slot, std::dextents<int64_t, 2>> span() const;
  };

  using DataT = Grid;

  static DataT parseInput(const std::string& input);
  static uint64_t runPart1(const DataT& input);
  static uint64_t runPart2(const DataT& input);
};