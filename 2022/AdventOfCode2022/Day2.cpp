#include "Day2.h"

#include <algorithm>
#include <map>
#include <numeric>
#include <ranges>

static Day2 s_day;

static const std::map<Day2::Hand, Day2::Hand> beats{
    {Day2::Hand::Rock, Day2::Hand::Scissors},
    {Day2::Hand::Paper, Day2::Hand::Rock},
    {Day2::Hand::Scissors, Day2::Hand::Paper},
};

Day2::DataT Day2::parseInput(const std::string& input) {
  std::vector<Strategy> strategies;
  std::stringstream ss(input);

  for (std::string line; std::getline(ss, line, '\n');) {
    Hand opponent = Hand::Rock;
    Hand me = Hand::Rock;
    switch (line[0]) {
      case 'A':
        opponent = Hand::Rock;
        break;
      case 'B':
        opponent = Hand::Paper;
        break;
      case 'C':
        opponent = Hand::Scissors;
        break;
    }
    switch (line[2]) {
      case 'X':
        me = Hand::Rock;
        break;
      case 'Y':
        me = Hand::Paper;
        break;
      case 'Z':
        me = Hand::Scissors;
        break;
    }
    strategies.emplace_back(opponent, me);
  }
  return strategies;
}

static int pointsForHand(Day2::Hand hand) {
  switch (hand) {
    case Day2::Hand::Rock:
      return 1;
    case Day2::Hand::Paper:
      return 2;
    case Day2::Hand::Scissors:
      return 3;
  }
  return 0;
}

static int pointsForResult(Day2::Hand opponent, Day2::Hand me) {
  if (opponent == me) return 3;
  switch (opponent) {
    case Day2::Hand::Rock:
      return me == Day2::Hand::Paper ? 6 : 0;
    case Day2::Hand::Paper:
      return me == Day2::Hand::Scissors ? 6 : 0;
    case Day2::Hand::Scissors:
      return me == Day2::Hand::Rock ? 6 : 0;
  }
  return 0;
}

static int scorePart1(Day2::Strategy strategy) {
  return pointsForHand(strategy.me) + pointsForResult(strategy.opponent, strategy.me);
}

int Day2::runPart1(const DataT& data) {
  auto scores = data | std::views::transform(scorePart1);
  return std::reduce(scores.begin(), scores.end());
}

static Day2::Hand myNeededHand(Day2::Strategy strategy) {
  switch (strategy.me) {
    case Day2::Hand::Rock:  // Lose
      return beats.at(strategy.opponent);
    case Day2::Hand::Paper:  // Draw
      return strategy.opponent;
    case Day2::Hand::Scissors:  // Win
      for (const auto& [victor, loser] : beats) {
        if (loser == strategy.opponent) return victor;
      }
  }
  return Day2::Hand::Rock;
}

static int scorePart2(Day2::Strategy strategy) {
  auto neededHand = myNeededHand(strategy);
  return pointsForHand(neededHand) + pointsForResult(strategy.opponent, neededHand);
}

int Day2::runPart2(const DataT& data) {
  auto scores = data | std::views::transform(scorePart2);
  return std::reduce(scores.begin(), scores.end());
}
