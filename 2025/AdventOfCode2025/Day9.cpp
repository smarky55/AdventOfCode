#include "Day9.h"

#include <algorithm>

static Day9 s_day;

Day9::DataT Day9::parseInput(const std::string& input) {
  std::stringstream stream{input};
  std::vector<Coord> coords;

  for (std::string line; std::getline(stream, line);) {
    std::stringstream lineStream{line};
    auto getNum = [&stream = lineStream]() {
      std::string str;
      std::getline(stream, str, ',');
      return std::stoll(str);
    };
    int64_t x = getNum();
    int64_t y = getNum();
    coords.emplace_back(x, y);
  }
  return coords;
}

uint64_t Day9::runPart1(const DataT& input) {
  uint64_t maxArea = 0;

  for (size_t i = 0; i < input.size() - 1; i++) {
    for (size_t j = i + 1; j < input.size(); j++) {
      const uint64_t area = std::abs(1 + input[i].x - input[j].x) * std::abs(1 + input[i].y - input[j].y);
      maxArea = std::max(area, maxArea);
    }
  }

  return maxArea;
}

namespace {
struct Rect {
  Coord c1;
  Coord c2;
  Coord c3() const {
    return {c1.x, c2.y};
  }
  Coord c4() const {
    return {c2.x, c1.y};
  }
  uint64_t area() const {
    return (1 + std::abs(c1.x - c2.x)) * (1 + std::abs(c1.y - c2.y));
  }
  bool contains(const Coord& coord) const {
    auto inRange = [](int64_t a, int64_t b, int64_t x) {
      if (a > b) {
        using std::swap;
        swap(a, b);
      }
      return a < x && x < b;
    };
    return inRange(c1.x, c2.x, coord.x) && inRange(c1.y, c2.y, coord.y);
  }
};

struct Edge {
  Coord start;
  Coord end;
};

bool inPolygon(const std::vector<Edge>& polygon, const Coord& coord) {
  
}

}  // namespace

uint64_t Day9::runPart2(const DataT& input) {
  // Create list of edges
  std::vector edges{Edge{.start = input.back(), .end = input.front()}};
  edges.reserve(input.size());
  for (size_t i = 0; i < input.size() - 1; i++) {
    edges.push_back(Edge{.start = input[i], .end = input[i + 1]});
  }

  // Loop through rectangles and collision check against edges
  uint64_t maxArea = 0;
  for (size_t i = 0; i < input.size() - 1; i++) {
    for (size_t j = i + 1; j < input.size(); j++) {
      Rect rect{.c1 = input[i], .c2 = input[j]};
      if (rect.area() > maxArea && inPolygon(edges, rect.c3()) && inPolygon(edges, rect.c4())) {
        maxArea = rect.area();
      }
    }
  }
  return maxArea;
}