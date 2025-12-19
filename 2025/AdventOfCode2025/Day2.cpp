#include "Day2.h"

static Day2 s_day;

Day2::DataT Day2::parseInput(const std::string& input) {
  std::vector<IDRange> ranges;
  std::stringstream stream{input};

  for (std::string range; std::getline(stream, range, ',');) {
    size_t dashPos = range.find('-');
    ranges.emplace_back(std::stoll(range.substr(0, dashPos)),
                        std::stoll(range.substr(dashPos + 1)));
  }
  return ranges;
}

static bool isInvalid(uint64_t id, uint64_t nPatterns) {
  std::string str = std::to_string(id);
  if (str.size() % nPatterns != 0) {
    // Magnitude of numbers must be divisible by number of patterns
    return false;
  }

  return std::ranges::all_of(
      std::string_view{str} | std::views::chunk(str.size() / nPatterns) |
          std::views::adjacent<2>,
      [](const auto& pair) -> bool {
        return std::ranges::equal(std::get<0>(pair), std::get<1>(pair));
      });
}

uint64_t Day2::runPart1(const DataT& input) {
  uint64_t invalidSum = 0;

  for (const auto& [start, end] : input) {
    for (uint64_t i = start; i <= end; i++) {
      if (isInvalid(i, 2)) {
        invalidSum += i;
      }
    }
  }

  return invalidSum;
}

uint64_t Day2::runPart2(const DataT& input) {
  uint64_t invalidSum = 0;

  for (const auto& [start, end] : input) {
    for (uint64_t id = start; id <= end; id++) {
      for (uint64_t nPatterns = 2; nPatterns < std::log10(id)+1; nPatterns++) {
        if (isInvalid(id, nPatterns)) {
          invalidSum += id;
          break;
        }
      }
    }
  }

  return invalidSum;
}
