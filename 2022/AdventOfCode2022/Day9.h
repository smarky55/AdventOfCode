#pragma once
#include "Solution.h"
#include "common.h"

class Day9 : public Solution<Day9, 9> {
 public:
  struct pos {
    int x = 0;
    int y = 0;
    auto operator<=>(const pos& rhs) const = default;
  };

  struct Rope {
    pos head;
    pos tail;
  };

  struct LongRope {
    std::vector<pos> points{10};
  };

  enum class Dir { right, left, up, down };

  struct Instruction {
    Dir direction;
    int count;
  };

  using DataT = std::vector<Instruction>;

  static Rope moveRope(Rope rope, Dir dir);
  static LongRope moveLongRope(LongRope rope, Dir dir);

  static DataT parseInput(const std::string& input);
  static int runPart1(const DataT& data);
  static int runPart2(const DataT& data);
};
