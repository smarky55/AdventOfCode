#include "Day1.h"

#include <string>
#include <vector>

static Day1 s_day;

Day1::DataT Day1::parseInput(const std::string& input) {
  auto data = std::vector<std::string>{};
  auto ss = std::stringstream(input);

  for (std::string line; std::getline(ss, line, '\n');) {
    data.push_back(line);
  }
  return data;
}

int Day1::runPart1(const DataT& input) {
  int res = 0;

  auto pred = [](auto val) {
    std::array nums = {'1', '2', '3', '4', '5', '6', '7', '8', '9', '0'};
    return std::ranges::find(nums, val) != nums.end();
  };

  for (const auto& line : input) {
    auto firstDigit = std::ranges::find_if(line, pred);
    if (firstDigit != line.end()) {
      res += (*firstDigit - '1' + 1) * 10;
    }

    auto secondDigit = std::ranges::find_if(std::views::reverse(line), pred);
    if (secondDigit != line.rend()) {
      res += (*secondDigit - '1' + 1);
    }
  }

  return res;
}

static std::map<std::string, int> targets = {
    {"1", 1},
    {"2", 2},
    {"3", 3},
    {"4", 4},
    {"5", 5},
    {"6", 6},
    {"7", 7},
    {"8", 8},
    {"9", 9},
    {"0", 0},
    {"one", 1},
    {"two", 2},
    {"three", 3},
    {"four", 4},
    {"five", 5},
    {"six", 6},
    {"seven", 7},
    {"eight", 8},
    {"nine", 9}};

static int findFirst(const std::string& line) {
  int firstPos = line.size()+1;
  int bestVal = 0;

  for (const auto& [val, num] : targets) {
    auto found = line.find(val);
    if (found != std::string::npos && found < firstPos) {
      bestVal = num;
      firstPos = found;
    }
  }

  return bestVal;
}

static int findLast(const std::string& line){
  int lastPos = -1;
  int bestNum = 0;

  for(const auto& [val, num] : targets){
    int loc = line.rfind(val);
    if (loc != std::string::npos && loc > lastPos){
      bestNum = num;
      lastPos = loc;
    }
  }

  return bestNum;
}

int Day1::runPart2(const DataT& input) {
  int res = 0;

  for (const auto& line : input){
    int first = findFirst(line);
    int last = findLast(line);
    std::cout << line << " " << first << last << std::endl;
    res += 10 * first + last;
  }

  return res;
}
