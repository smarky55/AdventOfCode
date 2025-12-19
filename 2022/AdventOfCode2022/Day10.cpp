#include "Day10.h"

static Day10 s_day;

Day10::DataT Day10::parseInput(const std::string& input) {
  std::vector<Instruction> instructions;
  std::stringstream ss{input};

  for (std::string line; std::getline(ss, line, '\n');) {
    if (line == "noop") {
      instructions.emplace_back(OpCode::noop);
    } else if (line.starts_with("addx")) {
      int i = std::stoi(line.substr(5));
      instructions.emplace_back(OpCode::addx, i);
    }
  }

  return instructions;
}

int Day10::runPart1(const DataT& data) {
  Computer computer;
  for (auto& instruction : data) {
    computer.onInstruction(instruction);
  }

  return computer.debugVal;
}

std::string Day10::runPart2(const DataT& data) {
  Computer computer;
  std::ranges::fill(computer.display, '.');
  for (auto& instruction : data) {
    computer.onInstruction(instruction);
  }

  std::string ret = "\n";
  for (int i = 0; i < 6; ++i){
    auto begin = computer.display.begin() + (i * 40);
    auto end = begin + 40;
    ret += std::string(begin, end) + "\n";
  }
  return ret;
}

void Day10::Computer::tick() {
  int scanx = clock % 40;
  if (scanx >= x-1 && x+1 >= scanx){
    display[clock] = '#';
  }
  clock++;

  if (clock >= debugTarget) {
    debugVal += x * debugTarget;
    debugTarget += 40;
  }
}

void Day10::Computer::onInstruction(const Instruction& inst) {
  switch (inst.code) {
    case OpCode::noop:
      noop();
      break;
    case OpCode::addx:
      addX(inst.data);
      break;
    default:
      break;
  }
}

void Day10::Computer::noop() {
  tick();
}

void Day10::Computer::addX(int val) {
  tick();
  tick();
  x += val;
}
