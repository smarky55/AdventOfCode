#include "Day8.h"

static Day8 s_day;

Day8::DataT Day8::parseInput(const std::string& input) {
  Thicket thicket;
  std::stringstream ss{input};

  for (std::string line; std::getline(ss, line, '\n');) {
    if (thicket.width == 0) {
      thicket.width = line.size();
    }
    thicket.height++;

    for (auto c : line) {
      thicket.trees.push_back(c - '0');
    }
  }

  return thicket;
}

template <std::random_access_iterator InputIt, typename OutputIt>
static void compute_visible(InputIt begin, InputIt end, OutputIt out, size_t stride) {
  int max = -1;
  while (begin < end) {
    if (*begin > max) {
      max = *begin;
      *out = true;
    }
    begin += stride;
    out += stride;
  }
}

int Day8::runPart1(const DataT& data) {
  std::vector<bool> visible(data.trees.size(), false);

  // Left to right rows
  for (int i = 0; i < data.height; i++) {
    size_t begin = i * data.width;
    size_t end = begin + data.width;
    compute_visible(
        data.trees.begin() + begin, data.trees.begin() + end, visible.begin() + begin, 1);
  }

  // Right to left rows
  for (int i = 0; i < data.height; i++) {
    size_t begin = i * data.width;
    size_t end = begin + data.width;
    compute_visible(
        data.trees.crbegin() + begin, data.trees.crbegin() + end, visible.rbegin() + begin, 1);
  }

  // Top to bottom columns
  for (int i = 0; i < data.width; i++) {
    size_t begin = i;
    size_t end = begin + (data.height - 1) * data.width;
    compute_visible(
        data.trees.begin() + begin, data.trees.begin() + end, visible.begin() + begin, data.width);
  }

  // Bottom to top columns
  for (int i = 0; i < data.width; i++) {
    size_t begin = i;
    size_t end = begin + (data.height - 1) * data.width;
    compute_visible(
        data.trees.crbegin() + begin,
        data.trees.crbegin() + end,
        visible.rbegin() + begin,
        data.width);
  }

  return std::ranges::count(visible, true);
}

int Day8::runPart2(const DataT& thicket) {
  std::vector<int> out(thicket.trees.size(), 0);

  auto index = [thicket](int x, int y) { return x + y * thicket.width; };

  for (int x = 0; x < thicket.width; ++x) {
    for (int y = 0; y < thicket.height; ++y) {
      int thisTree = thicket.trees[index(x, y)];
      int left = 0;
      int right = 0;
      int above = 0;
      int below = 0;

      // look left
      for (int i = x - 1; i >= 0; --i) {
        left++;
        if (thicket.trees[index(i, y)] >= thisTree) break;
      }

      // look right
      for (int i = x + 1; i < thicket.width; ++i) {
        right++;
        if (thicket.trees[index(i, y)] >= thisTree) break;
      }

      // look above
      for (int i = y - 1; i >= 0; --i) {
        above++;
        if (thicket.trees[index(x, i)] >= thisTree) break;
      }

      // look below
      for (int i = y + 1; i < thicket.height; ++i) {
        below++;
        if (thicket.trees[index(x, i)] >= thisTree) break;
      }

      out[index(x, y)] = left * right * above * below;
    }
  }

  return std::ranges::max(out);
}
