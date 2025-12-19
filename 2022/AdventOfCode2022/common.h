#pragma once

#include <algorithm>
#include <array>
#include <concepts>
#include <filesystem>
#include <format>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <ranges>
#include <regex>
#include <set>
#include <string>
#include <vector>

template <typename C, typename R>
static C range_to(R&& r) {
  return C{r.begin(), r.end()};
}