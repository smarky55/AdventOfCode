#include "Day8.h"

static Day8 s_day;

Day8::DataT Day8::parseInput(const std::string& input) {
  std::stringstream stream{input};
  Input ret;

  std::string pairsString;
  std::getline(stream, pairsString);
  ret.pairs = std::stoull(pairsString);

  for (std::string line; std::getline(stream, line);) {
    std::stringstream lineStream{line};
    auto getNum = [&stream = lineStream]() {
      std::string str;
      std::getline(stream, str, ',');
      return std::stoll(str);
    };
    int64_t x = getNum();
    int64_t y = getNum();
    int64_t z = getNum();
    ret.points.emplace_back(x, y, z);
  }

  return ret;
}

static int64_t sqr(int64_t x) {
  return x * x;
}

struct Edge {
  const Point* p1;
  const Point* p2;

  [[nodiscard]] int64_t lenSquared() const {
    return sqr(p1->x - p2->x) + sqr(p1->y - p2->y) + sqr(p1->z - p2->z);
  }
};

static bool operator<(const Edge& left, const Edge& right) {
  return left.lenSquared() < right.lenSquared();
}

struct Tree {
  std::set<const Point*> points;
  [[nodiscard]] bool contains(const Point* point) const {
    return points.contains(point);
  }
};

static bool operator<(const Tree& left, const Tree& right) {
  return left.points.size() < right.points.size();
}

static bool operator>(const Tree& left, const Tree& right) {
  return left.points.size() > right.points.size();
}

using TreeIter = std::vector<Tree>::iterator;

static TreeIter findTree(std::vector<Tree>& trees, const Point* point) {
  return std::ranges::find_if(trees, [point](const Tree& tree) { return tree.contains(point); });
}

static auto findTrees(std::vector<Tree>& trees, const Edge& edge) {
  return std::make_pair(findTree(trees, edge.p1), findTree(trees, edge.p2));
}

static bool isTree(const std::vector<Tree>& trees, TreeIter it) {
  return it != trees.end();
}

static Tree combineTrees(const std::vector<Tree>& trees, TreeIter tree1, TreeIter tree2, const Edge& edge) {
  Tree newTree;
  if (isTree(trees, tree1)) {
    newTree.points.insert_range(tree1->points);
  }
  if (isTree(trees, tree2)) {
    newTree.points.insert_range(tree2->points);
  }
  newTree.points.insert(edge.p1);
  newTree.points.insert(edge.p2);
  return newTree;
}

static void safeDelete(std::vector<Tree>& trees, TreeIter it) {
  if (isTree(trees, it)) {
    *it = trees.back();
    trees.pop_back();
  }
};

uint64_t Day8::runPart1(const DataT& input) {
  std::vector<Edge> edges;

  for (size_t i = 0; i < input.points.size() - 1; i++) {
    for (size_t j = i + 1; j < input.points.size(); j++) {
      edges.emplace_back(&input.points[i], &input.points[j]);
    }
  }

  std::sort(edges.begin(), edges.end());

  std::vector<Tree> trees;
  for (size_t i = 0; i < input.pairs; i++) {
    const Edge& edge = edges[i];
    if (auto [tree1, tree2] = findTrees(trees, edge);
        !isTree(trees, tree1) || !isTree(trees, tree2) || tree1 != tree2) {
      Tree newTree = combineTrees(trees, tree1, tree2, edge);
      if (tree1 > tree2) {
        using std::swap;
        swap(tree1, tree2);
      }
      
      safeDelete(trees, tree2);
      safeDelete(trees, tree1);
      trees.push_back(newTree);
    }
  }

  std::nth_element(trees.begin(), trees.begin() + 2, trees.end(), std::greater<Tree>{});

  return trees[0].points.size() * trees[1].points.size() * trees[2].points.size();
}

uint64_t Day8::runPart2(const DataT& input) {
  std::vector<Edge> edges;

  for (size_t i = 0; i < input.points.size() - 1; i++) {
    for (size_t j = i + 1; j < input.points.size(); j++) {
      edges.emplace_back(&input.points[i], &input.points[j]);
    }
  }

  std::sort(edges.begin(), edges.end());

  std::vector<Tree> trees;
  std::set<const Point*> usedPoints;
  for (const Edge& edge : edges) {
    if (auto [tree1, tree2] = findTrees(trees, edge);
        !isTree(trees, tree1) || !isTree(trees, tree2) || tree1 != tree2) {
      Tree newTree = combineTrees(trees, tree1, tree2, edge);
      if (tree1 > tree2) {
        using std::swap;
        swap(tree1, tree2);
      }

      safeDelete(trees, tree2);
      safeDelete(trees, tree1);
      trees.push_back(newTree);

      usedPoints.insert(edge.p1);
      usedPoints.insert(edge.p2);
      if (usedPoints.size() == input.points.size() && trees.size() == 1) {
        return edge.p1->x * edge.p2->x;
      }
    }
  }
  return 0;
}