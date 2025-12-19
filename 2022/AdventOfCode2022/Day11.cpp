#include "Day11.h"

static Day11 s_day;

// static Day11::DataT makeExample() {
//   return {
//       Day11::Monkey{
//           {79, 98}, [](int old) { return old * 19; }, [](int val) { return val % 23 == 0; }, 2,
//           3},
//       Day11::Monkey{
//           {54, 65, 75, 74},
//           [](int old) { return old + 6; },
//           [](int val) { return val % 19 == 0; },
//           2,
//           0},
//       Day11::Monkey{
//           {79, 60, 97},
//           [](int old) { return old * old; },
//           [](int val) { return val % 13 == 0; },
//           1,
//           3},
//       Day11::Monkey{
//           {74}, [](int old) { return old + 3; }, [](int val) { return val % 17 == 0; }, 0, 1},
//   };
// }
//
// static Day11::DataT makeInput() {
//   return {
//       Day11::Monkey{
//           {74, 73, 57, 77, 74},
//           [](int old) { return old * 11; },
//           [](int val) { return val % 19 == 0; },
//           6,
//           7},
//       Day11::Monkey{
//           {99, 77, 79},
//           [](int old) { return old + 8; },
//           [](int val) { return val % 2 == 0; },
//           6,
//           0},
//       Day11::Monkey{
//           {64, 67, 50, 96, 89, 82, 82},
//           [](int old) { return old + 1; },
//           [](int val) { return val % 3 == 0; },
//           5,
//           3},
//       Day11::Monkey{
//           {88}, [](int old) { return old * 7; }, [](int val) { return val % 17 == 0; }, 5, 4},
//       Day11::Monkey{
//           {80, 66, 98, 83, 70, 63, 57, 66},
//           [](int old) { return old + 4; },
//           [](int val) { return val % 13 == 0; },
//           0,
//           1},
//       Day11::Monkey{
//           {81, 93, 90, 61, 62, 64},
//           [](int old) { return old + 7; },
//           [](int val) { return val % 7 == 0; },
//           1,
//           4},
//       Day11::Monkey{
//           {69, 97, 88, 93},
//           [](int old) { return old * old; },
//           [](int val) { return val % 5 == 0; },
//           7,
//           2},
//       Day11::Monkey{
//           {59, 80}, [](int old) { return old + 6; }, [](int val) { return val % 11 == 0; }, 2,
//           3},
//   };
// }

static Day11::Monkey parseMonkey(std::stringstream& inputStream) {
  static const std::regex itemsRegex(R"(\d+)");
  static const std::regex operationRegex(R"(\s*Operation: new = old ([\+\*]) (\d+|old))");
  static const std::regex divisibleRegex(R"(\s*Test: divisible by (\d+))");
  static const std::regex throwRegex(R"(\s*If (?:true|false): throw to monkey (\d+))");

  Day11::Monkey monkey;

  std::string line;
  if (!std::getline(inputStream, line, '\n')) {
    throw std::exception("Invalid input");
  }

  auto itemsBegin = std::sregex_iterator(line.begin(), line.end(), itemsRegex);
  auto itemsEnd = std::sregex_iterator{};
  for (auto i = itemsBegin; i != itemsEnd; ++i) {
    std::smatch match = *i;
    monkey.items.push(std::stoi(match.str()));
  }

  if (!std::getline(inputStream, line, '\n')) {
    throw std::exception("Invalid input");
  }

  std::optional<Day11::Monkey::ItemT> operand;
  std::smatch operationMatch;
  if (std::regex_match(line, operationMatch, operationRegex)) {
    if (operationMatch[2] != "old") {
      operand = std::stoi(operationMatch[2]);
    }
    if (operationMatch[1] == "+") {
      monkey.operation = [operand](Day11::Monkey::ItemT old) -> Day11::Monkey::ItemT {
        return old + operand.value_or(old);
      };
    } else {
      monkey.operation = [operand](Day11::Monkey::ItemT old) -> Day11::Monkey::ItemT {
        return old * operand.value_or(old);
      };
    }
  }

  if (!std::getline(inputStream, line, '\n')) {
    throw std::exception("Invalid input");
  }

  std::smatch divisibleMatch;
  if (std::regex_match(line, divisibleMatch, divisibleRegex)) {
    monkey.divisor = std::stoi(divisibleMatch[1]);
  }

  if (!std::getline(inputStream, line, '\n')) {
    throw std::exception("Invalid input");
  }

  std::smatch throwMatch;
  if (std::regex_match(line, throwMatch, throwRegex)) {
    monkey.trueMonkey = std::stoi(throwMatch[1]);
  }

  if (!std::getline(inputStream, line, '\n')) {
    throw std::exception("Invalid input");
  }
  if (std::regex_match(line, throwMatch, throwRegex)) {
    monkey.falseMonkey = std::stoi(throwMatch[1]);
  }

  return monkey;
}

Day11::DataT Day11::parseInput(const std::string& input) {
  std::vector<Monkey> monkeys;
  std::stringstream ss{input};

  for (std::string line; std::getline(ss, line, '\n');) {
    if (line.starts_with("Monkey")) {
      monkeys.push_back(parseMonkey(ss));
    }
  }

  return monkeys;
}

int Day11::runPart1(const DataT& data) {
  auto monkeys = data;
  for (int round = 0; round < 20; ++round) {
    for (auto& monkey : monkeys) {
      while (!monkey.items.empty()) {
        Monkey::ItemT item = monkey.items.front();
        monkey.items.pop();
        item = monkey.operation(item);
        item /= 3;
        if (monkey.test(item)) {
          monkeys[monkey.trueMonkey].items.push(item);
        } else {
          monkeys[monkey.falseMonkey].items.push(item);
        }
        monkey.inspections++;
      }
    }
  }

  std::ranges::sort(monkeys, [](const Monkey& lhs, const Monkey& rhs) {
    return lhs.inspections > rhs.inspections;
  });

  return monkeys[0].inspections * monkeys[1].inspections;
}

Day11::Monkey::ItemT Day11::runPart2(const DataT& data) {
  int modProduct = 1;
  for (auto& monkey : data) {
    modProduct *= monkey.divisor;
  }

  auto monkeys = data;
  for (int round = 0; round < 10'000; ++round) {
    for (auto& monkey : monkeys) {
      while (!monkey.items.empty()) {
        Monkey::ItemT item = monkey.items.front();
        monkey.items.pop();
        item = monkey.operation(item);
        item %= modProduct;
        if (monkey.test(item)) {
          monkeys[monkey.trueMonkey].items.push(item);
        } else {
          monkeys[monkey.falseMonkey].items.push(item);
        }
        monkey.inspections++;
      }
    }
  }

  std::ranges::sort(monkeys, [](const Monkey& lhs, const Monkey& rhs) {
    return lhs.inspections > rhs.inspections;
  });

  return monkeys[0].inspections * monkeys[1].inspections;
}

Day11::Monkey::Monkey(
    std::initializer_list<ItemT> items,
    std::function<ItemT(ItemT)> operation,
    int divisor,
    int trueMonkey,
    int falseMonkey)
    : items(items),
      operation(operation),
      divisor(divisor),
      trueMonkey(trueMonkey),
      falseMonkey(falseMonkey),
      inspections(0) {
}
