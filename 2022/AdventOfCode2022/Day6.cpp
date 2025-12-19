#include "Day6.h"

static Day6 s_day;

Day6::DataT Day6::parseInput(const std::string& input) {
  return input;
}

int Day6::runPart1(const DataT& data) {
  for (int i = 0; i < data.length() - 4; ++i) {
    std::set<char> set{data.begin() + i, data.begin() + i + 4};
    if (set.size() == 4) {
      return i + 4;
    }
  }
  return 0;
}

int Day6::runPart2(const DataT& data) {
  for (int i = 0; i < data.length() - 14; ++i) {
    std::set<char> set{data.begin() + i, data.begin() + i + 14};
    if (set.size() == 14) {
      return i + 14;
    }
  }
  return 0;
}
