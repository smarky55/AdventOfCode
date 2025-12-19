#include <iostream>

#include "Solution.h"

int main() {
  std::cout << "Enter day: ";

  int day;
  std::cin >> day;

  if (Solutions::get().solutions.contains(day)) {
    Solutions::get().solutions.at(day)->run();
  } else {
    std::cout << "Day not available." << std::endl;
  }
}
