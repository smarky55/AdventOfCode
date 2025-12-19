#pragma once
#include "Solution.h"
#include "common.h"

class Day10 : public Solution<Day10, 10> {
 public:
  enum class OpCode {
    noop,
    addx,
  };

  struct Instruction {
    OpCode code;
    int data;
  };

  struct Computer {
    int clock = 0;
    int x = 1;

    int debugTarget = 20;
    int debugVal = 0;

    std::array<char, 40 * 6> display;

    void tick();
    void onInstruction(const Instruction& inst);

    void noop();
    void addX(int val);
  };

  using DataT = std::vector<Instruction>;

  static DataT parseInput(const std::string& input);
  static int runPart1(const DataT& data);
  static std::string runPart2(const DataT& data);
};
