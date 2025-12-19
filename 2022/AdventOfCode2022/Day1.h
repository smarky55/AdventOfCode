#pragma once
#include "Solution.h"

#include <vector>

class Day1 : public Solution<Day1, 1> {
 public:
  struct Elf {
    std::vector<int> calories;
  };
  using DataT = std::vector<Elf>;

  static std::vector<Elf> parseInput(const std::string& input);
  static int runPart1(const std::vector<Elf>& elves);
  static int runPart2(const std::vector<Elf>& elves);
};
