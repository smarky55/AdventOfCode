#include "Day1.h"

#include <algorithm>
#include <numeric>
#include <ranges>

static Day1 s_day;

std::vector<Day1::Elf> Day1::parseInput(const std::string& input) {
  auto elves = std::vector<Elf>{Elf{}};
  auto ss = std::stringstream(input);

  for (std::string line; std::getline(ss, line, '\n');) {
    if (line.empty()) {
      elves.emplace_back();
    } else {
      elves.back().calories.push_back(std::stoi(line));
    }
  }

  return elves;
}

int Day1::runPart1(const std::vector<Elf>& elves) {
  return std::ranges::max(elves | std::views::transform([](const Elf& elf) {
                            return std::reduce(elf.calories.begin(), elf.calories.end());
                          }));
}

int Day1::runPart2(const std::vector<Elf>& elves) {
  auto caloriesView = elves | std::views::transform([](const Elf& elf) {
                        return std::reduce(elf.calories.begin(), elf.calories.end());
                      });
  std::vector<int> calories{caloriesView.begin(), caloriesView.end()};
  std::ranges::partial_sort(calories, calories.begin() + 3, std::greater<int>{});
  return std::reduce(calories.begin(), calories.begin() + 3);
}
