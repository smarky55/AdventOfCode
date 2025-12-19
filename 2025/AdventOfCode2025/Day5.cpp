#include "Day5.h"

static Day5 s_day;

Day5::DataT Day5::parseInput(const std::string& input) {
  Pantry pantry;
  std::stringstream stream(input);

  for (std::string line; std::getline(stream, line) && !line.empty();) {
    const size_t dashPos = line.find('-');
    pantry.validRanges.emplace_back(std::stoll(line.substr(0, dashPos)), std::stoll(line.substr(dashPos + 1)));
  }

  for (std::string line; std::getline(stream, line);) {
    pantry.ingredients.emplace_back(std::stoll(line));
  }
  return pantry;
}

uint64_t Day5::runPart1(const DataT& input) {
  uint64_t numFresh = 0;

  for (uint64_t id : input.ingredients) {
    for (const auto [start, end] : input.validRanges) {
      if (start <= id && id <= end) {
        numFresh++;
        break;
      }
    }
  }

  return numFresh;
}

uint64_t Day5::runPart2(const DataT& input) {
  std::vector ranges{input.validRanges};
  std::ranges::sort(ranges, [](const auto& left, const auto& right) {
    return (left.start < right.start) || (left.start == right.start && left.end < right.end);
  });

  struct Acc {
    Range currRange{0, 0};
    uint64_t total = 0;
  };

  auto res = std::ranges::fold_left(ranges, Acc{}, [](const Acc& acc, const Range& range) {
    Acc ret = acc;
    if (ret.currRange.end < range.start) {
      ret.total += 1+ ret.currRange.end - ret.currRange.start;
      ret.currRange = range;
    } else {
      ret.currRange.end = std::max(ret.currRange.end, range.end);
    }
    return ret;
  });

  return res.total + res.currRange.end - res.currRange.start;
}