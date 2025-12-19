#include "Day3.h"

static Day3 s_day;

Day3::DataT Day3::parseInput(const std::string& input) {
  std::vector<std::string> banks;
  std::stringstream stream{input};
  for (std::string bank; std::getline(stream, bank);) {
    banks.push_back(bank);
  }
  return banks;
}

static size_t findPeak(const std::string& bank, int64_t start, int64_t end) {
  char maxVal = '0';
  size_t maxPos = end;
  for (int64_t i = end - 1; i >= start; i--) {
    if (bank[i] >= maxVal) {
      maxVal = bank[i];
      maxPos = i;
    }
  }
  return maxPos;
}

static uint64_t toInt(char digit) { return digit - '0'; }

uint64_t Day3::runPart1(const DataT& input) {
  uint64_t totalJoltage = 0;

  for (const auto& bank : input) {
    size_t bat1Pos = findPeak(bank, 0, bank.size() - 1);
    size_t bat2Pos = findPeak(bank, bat1Pos + 1, bank.size());
    totalJoltage += toInt(bank[bat1Pos]) * 10 + toInt(bank[bat2Pos]);
  }
  return totalJoltage;
}

uint64_t Day3::runPart2(const DataT& input) {
  uint64_t totalJoltage = 0;
  int64_t numBatteries = 12;
  for (const auto& bank : input) {
    int64_t lastPos = 0;
    for (int i = 1; i <= numBatteries; i++)
    {
      lastPos = findPeak(bank, lastPos, bank.size() - numBatteries + i);
      totalJoltage += toInt(bank[lastPos]) * std::pow(10, numBatteries - i);
      lastPos++;
    }
  }
  return totalJoltage;
}
