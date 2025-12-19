#pragma once
#include "Solution.h"
#include "common.h"
class Day12 : public Solution<Day12, 12> {
 public:
  struct Pos {
    int x = 0;
    int y = 0;
    std::strong_ordering operator<=>(const Pos& other) const = default;
  };

  struct HeightMap {
    std::vector<int> heights;
    int width = 0;
    int height = 0;
    Pos begin;
    Pos end;

    int index(Pos pos) const;
    Pos pos(int index) const;
  };
  using DataT = HeightMap;

  struct Node {
    Node(Pos pos) : pos(pos){};
    Pos pos;
    std::vector<Node*> reachable;
    int distance = std::numeric_limits<int>::max();
    Node* prev = nullptr;
  };

  static DataT parseInput(const std::string& input);
  static int runPart1(const DataT& data);
  static int runPart2(const DataT& data);
};
