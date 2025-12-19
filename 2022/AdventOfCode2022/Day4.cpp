#include "Day4.h"

static Day4 s_day;

Day4::DataT Day4::parseInput(const std::string& input) {
  std::vector<Pair> pairs;
  std::stringstream ss{input};

  for (std::string line; std::getline(ss, line, '\n');) {
    int startA, endA, startB, endB;
    char buff;
    std::stringstream lineStream{line};
    lineStream >> startA >> buff >> endA >> buff >> startB >> buff >> endB;
    auto rangeA = std::views::iota(startA, endA+1);
    auto rangeB = std::views::iota(startB, endB+1);
    pairs.emplace_back(range_to<std::vector<int>>(rangeA), range_to<std::vector<int>>(rangeB));
  }
  return pairs;
}

int Day4::runPart1(const DataT& data) {
  auto fullyContains = [](const Pair& pair) {
    return std::ranges::includes(pair.first, pair.second) ||
           std::ranges::includes(pair.second, pair.first);
  };
  return std::ranges::count_if(data, fullyContains);
}

int Day4::runPart2(const DataT& data) {
  auto overlaps = [](const Pair& pair) {
    std::vector<int> overlap;
    std::ranges::set_intersection(pair.first, pair.second, std::back_inserter(overlap));
    return !overlap.empty();
  };
  return std::ranges::count_if(data, overlaps);
}
