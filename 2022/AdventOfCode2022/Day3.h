#pragma once

#include "Solution.h"
#include "common.h"

struct Day3 : public Solution<Day3, 3> {
  struct Backpack {
    Backpack(const std::string& all, const std::string& front, const std::string& back)
        : all(all), front(front), back(back) {
    }
    Backpack(const Backpack& other) : all(other.all), front(other.front), back(other.back) {
    }
    std::string all;
    std::string front;
    std::string back;
  };
  using DataT = std::vector<Backpack>;

  static DataT parseInput(const std::string& input);
  static int runPart1(const DataT& data);
  static int runPart2(const DataT& data);
};
