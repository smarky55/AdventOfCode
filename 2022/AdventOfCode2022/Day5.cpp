#include "Day5.h"

#include <regex>

static Day5 s_day;

Day5::DataT Day5::parseInput(const std::string& input) {
  Data data;
  std::stringstream ss{input};

  std::vector<std::vector<char>> tempStacks;

  for (std::string line; std::getline(ss, line, '\n');) {
    if (tempStacks.empty()) {  // Setup initial stacks
      tempStacks.resize((line.length() + 1) / 4);
    }

    if (line.empty()) break;  // Finished parsing stacks
    if (line.find('[') == std::string::npos) continue;
    for (int i = 0; i < line.length(); i += 4) {
      std::string crate = line.substr(i, 3);
      if (crate.find('[') != std::string::npos) {
        tempStacks[i / 4].push_back(crate[1]);
      }
    }
  }

  data.stacks.resize(tempStacks.size());
  for (int i = 0; i < tempStacks.size(); ++i) {
    for (auto it = tempStacks[i].crbegin(); it != tempStacks[i].crend(); it++) {
      data.stacks[i].push(*it);
    }
  }

  std::regex operationRegex("move (\\d+) from (\\d+) to (\\d+)");
  std::smatch match;
  for (std::string line; std::getline(ss, line, '\n');) {
    if (std::regex_match(line, match, operationRegex)) {
      data.operations.emplace_back(
          std::stoi(match[1]), std::stoi(match[2]) - 1, std::stoi(match[3]) - 1);
    }
  }

  return data;
}

std::string Day5::runPart1(const DataT& data) {
  Data myData = data;
  for (auto& operation : myData.operations) {
    for (int i = 0; i < operation.count; i++) {
      myData.stacks[operation.to].push(myData.stacks[operation.from].top());
      myData.stacks[operation.from].pop();
    }
  }

  std::string result;
  for (auto& stack : myData.stacks) {
    result.push_back(stack.top());
  }
  return result;
}

std::string Day5::runPart2(const DataT& data) {
  Data myData = data;
  for (auto& operation : myData.operations) {
    std::vector<char> temp;
    for (int i = 0; i < operation.count; i++) {
      temp.push_back(myData.stacks[operation.from].top());
      myData.stacks[operation.from].pop();
    }
    for(auto it = temp.rbegin(); it != temp.rend(); it++) {
      myData.stacks[operation.to].push(*it);
    }
  }

  std::string result;
  for (auto& stack : myData.stacks) {
    result.push_back(stack.top());
  }
  return result;
}
