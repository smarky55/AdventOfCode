#include <iostream>

#include "Day1.h"
#include "Day2.h"
#include "Day3.h"
#include "Day4.h"

int main() {
  std::cout << "Enter day: ";

  int day;
  std::cin >> day;

  if (Solutions::get().solutions.contains(day)){
    Solutions::get().solutions.at(day)->run();
  } else {
    std::cout << "Day not available." << std::endl;
  }
}