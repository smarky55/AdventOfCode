#include "Day3.h"

static Day3 s_day;

Day3::DataT Day3::parseInput(const std::string& input) {
  std::vector<Day3::Backpack> backpacks;
  std::stringstream ss{input};

  for (std::string line; std::getline(ss, line, '\n');) {
    std::string front = line.substr(0, line.length() / 2);
    std::string back = line.substr(line.length() / 2);
    backpacks.emplace_back(line, front, back);
  }

  return backpacks;
}

int Day3::runPart1(const DataT& data) {
  auto duplicate = [](Backpack backpack) {
    std::ranges::sort(backpack.back);
    std::ranges::sort(backpack.front);
    std::string result;
    std::ranges::set_intersection(backpack.front, backpack.back, std::back_inserter(result));
    return result;
  };

  auto priority = [](const std::string& duplicate) {
    if (duplicate[0] >= 'a') return 1 + (duplicate[0] - 'a');
    return 27 + (duplicate[0] - 'A');
  };

  auto priorities = data | std::views::transform(duplicate) | std::views::transform(priority);
  return std::reduce(priorities.begin(), priorities.end());
}

int Day3::runPart2(const DataT& data) {
  auto getBadge = [](auto& backpacks) {
    std::ranges::sort(backpacks[0].all);
    std::ranges::sort(backpacks[1].all);
    std::ranges::sort(backpacks[2].all);
    std::string temp, result;
    std::ranges::set_intersection(backpacks[0].all, backpacks[1].all, std::back_inserter(temp));
    std::ranges::set_intersection(backpacks[2].all, temp, std::back_inserter(result));
    return result;
  };
  auto priority = [](const std::string& duplicate) {
    if (duplicate[0] >= 'a') return 1 + (duplicate[0] - 'a');
    return 27 + (duplicate[0] - 'A');
  };

  std::vector<std::array<Backpack, 3>> groups;
  for (int i = 0; i < data.size(); i += 3) {
    auto it = data.begin() + i;
    groups.push_back({*it, *(it + 1), *(it + 2)});
  }
  auto priorities = groups | std::views::transform(getBadge) | std::views::transform(priority);
  return std::reduce(priorities.begin(), priorities.end());
}
