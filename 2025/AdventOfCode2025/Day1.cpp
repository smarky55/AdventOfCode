#include "Day1.h"

static Day1 s_day;

Day1::DataT Day1::parseInput(const std::string& input) {
  auto data = std::vector<int>{};
  auto ss = std::stringstream{input};

  for (std::string line; std::getline(ss, line);) {
    std::string distanceStr = line.substr(1);
    data.emplace_back(std::stoi(distanceStr) * (line[0] == 'R' ? 1 : -1));
  }

  return data;
}

int Day1::runPart1(const DataT& input) {
  int current = 50;
  int zeroes = 0;
  for (const int rotation : input) {
    current = ((current + rotation) % 100 + 100) % 100;
    if (current == 0) {
      zeroes++;
    }
  }
  return zeroes;
}

int Day1::runPart2(const DataT& input) {
  int current = 50;
  int zeroes = 0;
  for (const int rotation : input) {
    int nextAbs = current + rotation;
    zeroes += std::abs(nextAbs / 100);
    if (nextAbs <= 0 && current != 0)
    {
      zeroes++;
    }
    current = ((nextAbs) % 100 + 100) % 100;
  }
  return zeroes;
}
