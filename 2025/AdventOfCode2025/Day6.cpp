#include "Day6.h"

#include <mdspan>

static Day6 s_day;

static std::string trim(const std::string& str) {
  const auto strBegin = str.find_first_not_of(' ');
  if (strBegin == std::string::npos) return "";  // no content

  const auto strEnd = str.find_last_not_of(' ');
  const auto strRange = strEnd - strBegin + 1;

  return str.substr(strBegin, strRange);
}

Day6::DataT Day6::parseInput(const std::string& input) {
  return input;
}

static std::vector<Day6::Problem> parsePart1(const std::string& input) {
  auto range = input | std::views::slide(2) | std::views::filter([](const auto& pair) {
                 return !std::ranges::all_of(pair, [](auto chr) { return chr == ' '; });
               }) |
               std::views::transform([](const auto& range) { return *range.begin(); });
  auto string = std::stringstream(std::string(range.begin(), range.end()));

  std::vector<std::stringstream> lines;
  for (std::string line; std::getline(string, line);) {
    lines.emplace_back(trim(line));
  }

  std::vector<Day6::Problem> problems;
  while (!lines[0].eof()) {
    Day6::Problem problem;
    for (int i = 0; i < lines.size() - 1; i++) {
      std::string num;
      std::getline(lines[i], num, ' ');
      problem.num.emplace_back(std::stoull(num));
    }
    std::string op;
    std::getline(lines[lines.size() - 1], op, ' ');
    problem.op = op == "+" ? Day6::Problem::Add : Day6::Problem::Multiply;
    problems.push_back(problem);
  }

  return problems;
}

uint64_t Day6::runPart1(const DataT& input) {
  auto problems = parsePart1(input);
  return std::ranges::fold_left(
      problems | std::views::transform([](const Problem& problem) {
        if (problem.op == Problem::Add) {
          return std::ranges::fold_left(problem.num, 0, std::plus<uint64_t>());
        } else {
          return std::ranges::fold_left(problem.num, 1, std::multiplies<uint64_t>());
        }
      }),
      0,
      std::plus<uint64_t>());
}

uint64_t Day6::runPart2(const DataT& input) {
  const int64_t width = input.find('\n') + 1;
  const int64_t height = input.size() / width;
  const auto span = std::mdspan<const char, std::dextents<int64_t, 2>, std::layout_left>(input.data(), width, height);

  uint64_t acc = 0;
  std::vector<uint64_t> nums;
  for (int64_t i = width - 2; i >= 0; i--) {
    uint64_t n = 0;
    for (int64_t j = 0; j < height - 1; j++) {
      if (span[i, j] != ' ') {
        n = n * 10 + span[i, j] - '0';
      }
    }
    if (n > 0) {
      nums.push_back(n);
    }
    if (span[i, height - 1] == '+') {
      acc += std::ranges::fold_left(nums, 0, std::plus<uint64_t>());
      nums.clear();
    } else if (span[i, height - 1] == '*') {
      acc += std::ranges::fold_left(nums, 1, std::multiplies<uint64_t>());
      nums.clear();
    }
  }
  return acc;
}