#include "Day9.h"

static Day9 s_day;

Day9::DataT Day9::parseInput(const std::string& input) {
  std::vector<Instruction> instructions;
  std::stringstream ss{input};

  for (std::string line; std::getline(ss, line, '\n');) {
    std::stringstream lineStream{line};
    char dirChar;
    int count;
    lineStream >> dirChar >> count;
    Dir dir = Dir::right;
    switch (dirChar) {
      case 'U':
        dir = Dir::up;
        break;
      case 'D':
        dir = Dir::down;
        break;
      case 'L':
        dir = Dir::left;
        break;
      case 'R':
        dir = Dir::right;
        break;
      default:
        break;
    }
    instructions.emplace_back(dir, count);
  }

  return instructions;
}

Day9::Rope Day9::moveRope(Rope rope, Dir dir) {
  if (dir == Dir::right) {
    if (rope.tail.x < rope.head.x) {
      rope.tail = rope.head;
    }
    rope.head.x++;
  } else if (dir == Dir::left) {
    if (rope.tail.x > rope.head.x) {
      rope.tail = rope.head;
    }
    rope.head.x--;
  } else if (dir == Dir::down) {
    if (rope.tail.y > rope.head.y) {
      rope.tail = rope.head;
    }
    rope.head.y--;
  } else if (dir == Dir::up) {
    if (rope.tail.y < rope.head.y) {
      rope.tail = rope.head;
    }
    rope.head.y++;
  }
  return rope;
}

Day9::LongRope Day9::moveLongRope(LongRope rope, Dir dir) {
  switch (dir) {
    case Day9::Dir::right:
      rope.points.front().x++;
      break;
    case Day9::Dir::left:
      rope.points.front().x--;
      break;
    case Day9::Dir::up:
      rope.points.front().y++;
      break;
    case Day9::Dir::down:
      rope.points.front().y--;
      break;
  }

  for (int i = 1; i < rope.points.size(); ++i) {
    auto prev = rope.points[i - 1];
    auto& cur = rope.points[i];
    bool isLeft = cur.x < prev.x - 1;
    bool isRight = cur.x > prev.x + 1;
    bool isBelow = cur.y < prev.y - 1;
    bool isAbove = cur.y > prev.y + 1;
    if (isLeft) {
      cur.x = prev.x - 1;
    } else if (isRight) {
      cur.x = prev.x + 1;
    } else if (isAbove || isBelow) {
      cur.x = prev.x;
    }

    if (isBelow) {
      cur.y = prev.y - 1;
    } else if (isAbove) {
      cur.y = prev.y + 1;
    } else if (isLeft || isRight) {
      cur.y = prev.y;
    }
  }

  return rope;
}

int Day9::runPart1(const DataT& data) {
  Rope rope;
  std::set<pos> tailPos{rope.tail};
  for (auto& instruction : data) {
    for (int i = 0; i < instruction.count; ++i) {
      rope = moveRope(rope, instruction.direction);
      tailPos.insert(rope.tail);
    }
  }
  return tailPos.size();
}

int Day9::runPart2(const DataT& data) {
  LongRope rope;
  std::set<pos> tailPos{rope.points.back()};
  for (auto& instruction : data) {
    for (int i = 0; i < instruction.count; ++i) {
      rope = moveLongRope(rope, instruction.direction);
      tailPos.insert(rope.points.back());
    }
  }
  return tailPos.size();
}
