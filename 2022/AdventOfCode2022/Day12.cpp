#include "Day12.h"

#include <queue>

static Day12 s_day;

static constexpr int END_HEIGHT = ('z' - 'a');

Day12::DataT Day12::parseInput(const std::string& input) {
  HeightMap map;
  map.heights.reserve(std::ranges::count_if(input, [](char c) { return c != '\n'; }));
  std::stringstream ss{input};

  int y = 0;
  for (std::string line; std::getline(ss, line, '\n');) {
    for (int x = 0; x < line.length(); ++x) {
      if (line[x] == 'S') {
        map.begin = {x, y};
        map.heights.push_back(0);
      } else if (line[x] == 'E') {
        map.end = {x, y};
        map.heights.push_back(END_HEIGHT);  // E is highest point
      } else {
        map.heights.push_back(line[x] - 'a');
      }
      map.width = x + 1;
    }
    ++y;
    map.height = y;
  }

  return map;
}

static void makeNodes(const Day12::DataT& map, std::vector<std::unique_ptr<Day12::Node>>& nodes) {
  for (int y = 0; y < map.height; ++y) {
    for (int x = 0; x < map.width; ++x) {
      Day12::Pos pos = {x, y};
      int index = map.index(pos);
      nodes.push_back(std::make_unique<Day12::Node>(pos));
    }
  }
}

static void makeConnections(
    const Day12::DataT& map, std::vector<std::unique_ptr<Day12::Node>>& nodes) {
  for (int y = 0; y < map.height; ++y) {
    for (int x = 0; x < map.width; ++x) {
      Day12::Pos pos = {x, y};
      int index = map.index(pos);
      int height = map.heights[index];

      if (x < map.width - 1) {
        Day12::Pos right = {x + 1, y};
        int rightIndex = map.index(right);
        int delta = map.heights[rightIndex] - height;
        if (delta <= 1) {
          nodes[index]->reachable.push_back(nodes[rightIndex].get());
        }
        if (-delta <= 1) {
          nodes[rightIndex]->reachable.push_back(nodes[index].get());
        }
      }

      if (y < map.height - 1) {
        Day12::Pos down = {x, y + 1};
        int downIndex = map.index(down);
        int delta = map.heights[downIndex] - height;
        if (delta <= 1) {
          nodes[index]->reachable.push_back(nodes[downIndex].get());
        }
        if (-delta <= 1) {
          nodes[downIndex]->reachable.push_back(nodes[index].get());
        }
      }
    }
  }
}

static ptrdiff_t minNode(const std::vector<Day12::Node*>& nodes) {
  return std::distance(
      nodes.begin(),
      std::min_element(
          nodes.begin(), nodes.end(), [](const Day12::Node* lhs, const Day12::Node* rhs) {
            return lhs->distance < rhs->distance;
          }));
}

int Day12::runPart1(const DataT& map) {
  std::vector<std::unique_ptr<Node>> nodes;
  std::vector<Node*> unvisited;

  makeNodes(map, nodes);
  makeConnections(map, nodes);
  nodes[map.index(map.begin)]->distance = 0;
  for (auto& node : nodes) {
    unvisited.push_back(node.get());
  }

  while (!unvisited.empty()) {
    int minIndex = minNode(unvisited);
    Node* thisNode = unvisited[minIndex];
    unvisited.erase(unvisited.begin() + minIndex);

    if (thisNode->distance == std::numeric_limits<int>::max()) {
      // We have no more accessible nodes
      break;
    }

    int distance = thisNode->distance + 1;
    bool gotReachable = false;
    for (auto& node : thisNode->reachable) {
      if (node->distance > distance && std::ranges::find(unvisited, node) != unvisited.end()) {
        gotReachable = true;
        node->distance = distance;
        node->prev = thisNode;
      }
    }
  }

  return nodes[map.index(map.end)]->distance;
}

int Day12::runPart2(const DataT& data) {
  DataT map = data;
  std::ranges::transform(
      map.heights, map.heights.begin(), [](int height) { return END_HEIGHT - height; });

  std::vector<std::unique_ptr<Node>> nodes;
  std::vector<Node*> unvisited;

  makeNodes(map, nodes);
  makeConnections(map, nodes);
  nodes[map.index(map.end)]->distance = 0;
  for (auto& node : nodes) {
    unvisited.push_back(node.get());
  }

  while (!unvisited.empty()) {
    int minIndex = minNode(unvisited);
    Node* thisNode = unvisited[minIndex];
    unvisited.erase(unvisited.begin() + minIndex);

    if (thisNode->distance == std::numeric_limits<int>::max()) {
      // We have no more accessible nodes
      break;
    }

    int distance = thisNode->distance + 1;
    bool gotReachable = false;
    for (auto& node : thisNode->reachable) {
      if (node->distance > distance && std::ranges::find(unvisited, node) != unvisited.end()) {
        gotReachable = true;
        node->distance = distance;
        node->prev = thisNode;
      }
    }
  }

  return std::ranges::min(
      nodes | std::views::filter([&map](const auto& node) {
        return map.heights[map.index(node->pos)] == END_HEIGHT;
      }) |
      std::views::transform([](const auto& node) { return node->distance; }));
}

int Day12::HeightMap::index(Pos pos) const {
  return pos.x + pos.y * width;
}

Day12::Pos Day12::HeightMap::pos(int index) const {
  return {index % width, index / width};
}
