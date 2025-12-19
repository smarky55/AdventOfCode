#pragma once

#include "Solution.h"
#include "common.h"

#include <stack>

struct Day5 : public Solution<Day5, 5> {
  struct Operation {
    int count;
    int from;
    int to;
  };

  struct Data {
    std::vector<std::stack<char>> stacks;
    std::vector<Operation> operations;
  };

  using DataT = Data;

  static DataT parseInput(const std::string& input);
  static std::string runPart1(const DataT& data);
  static std::string runPart2(const DataT& data);
};
