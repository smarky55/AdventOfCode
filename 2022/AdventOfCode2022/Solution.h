#pragma once

#include "common.h"

struct SolutionBase {
  virtual void run() const = 0;
};

class Solutions {
 public:
  static Solutions& get();

  std::map<int, SolutionBase*> solutions;
};

template <typename DayT, int day>
class Solution : public SolutionBase {
 public:
  void run() const override;

 protected:
  Solution();

  static std::string loadInput(bool example);
};

template <typename DayT, int day>
void Solution<DayT, day>::run() const {
  std::string exampleInput = loadInput(true);
  typename DayT::DataT exampleData = DayT::parseInput(exampleInput);

  std::string input = loadInput(false);
  typename DayT::DataT data = DayT::parseInput(input);

  std::cout << "Example part 1: " << DayT::runPart1(exampleData) << std::endl;
  std::cout << "Part 1: " << DayT::runPart1(data) << std::endl;

  std::cout << "Example part 2: " << DayT::runPart2(exampleData) << std::endl;
  std::cout << "Part 2: " << DayT::runPart2(data) << std::endl;
}

template <typename DayT, int day>
inline Solution<DayT, day>::Solution() {
  Solutions::get().solutions[day] = this;
}

template <typename DayT, int day>
std::string Solution<DayT, day>::loadInput(bool example) {
  std::filesystem::path inputPath{
      std::format("input/{}_{}.txt", day, example ? "example" : "input")};
  std::ifstream input{inputPath};
  std::stringstream buffer;
  buffer << input.rdbuf();
  return buffer.str();
}