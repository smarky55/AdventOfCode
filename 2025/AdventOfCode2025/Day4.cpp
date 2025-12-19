#include "Day4.h"

#include <print>

static Day4 s_day;

Day4::Grid::Grid(const std::vector<Slot>& slots, int64_t width, int64_t height)
    : slots(slots), width(width), height(height) {
}

std::mdspan<const Day4::Slot, std::dextents<int64_t, 2>> Day4::Grid::span() const {
  return std::mdspan<const Slot, std::dextents<int64_t, 2>>{slots.data(), width, height};
}

Day4::DataT Day4::parseInput(const std::string& input) {
  int64_t width = 0;
  int64_t height = 0;
  std::vector<Slot> slots;
  bool gotWidth = false;

  for (char slot : input) {
    switch (slot) {
      case '@': {
        slots.emplace_back(true);
        if (!gotWidth) {
          width++;
        }
        break;
      }
      case '.': {
        slots.emplace_back(false);
        if (!gotWidth) {
          width++;
        }
        break;
      }
      case '\n': {
        gotWidth = true;
        height++;
        break;
      }
      default:
        std::print("What?");
        break;
    }
  }
  return Grid(slots, width, height);
}

static bool isOccupied(std::mdspan<const Day4::Slot, std::dextents<int64_t, 2>> grid, int64_t x, int64_t y) {
  if (x < 0 || x >= grid.extent(0) || y < 0 || y >= grid.extent(1)) {
    return false;
  }
  return grid[x, y].occupied;
}

uint64_t Day4::runPart1(const DataT& input) {
  uint64_t accessible = 0;

  auto grid = input.span();
  std::array<std::array<int64_t, 2>, 8> offsets = {
      std::array<int64_t, 2>{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};
  for (int64_t x = 0; x < input.width; x++) {
    for (int64_t y = 0; y < input.height; y++) {
      if (grid[x, y].occupied) {
        uint64_t numAdjacent = std::ranges::count_if(
            offsets, [grid, x, y](const auto& offset) { return isOccupied(grid, x + offset[0], y + offset[1]); });
        if (numAdjacent < 4) {
          accessible++;
        }
      }
    }
  }

  return accessible;
}

static std::vector<std::array<int64_t, 2>> findAccessible(
    std::mdspan<const Day4::Slot, std::dextents<int64_t, 2>> grid) {
  std::vector<std::array<int64_t, 2>> accessible;
  std::array<std::array<int64_t, 2>, 8> offsets = {
      std::array<int64_t, 2>{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};
  for (int64_t x = 0; x < grid.extent(0); x++) {
    for (int64_t y = 0; y < grid.extent(1); y++) {
      if (grid[x, y].occupied) {
        uint64_t numAdjacent = std::ranges::count_if(
            offsets, [grid, x, y](const auto& offset) { return isOccupied(grid, x + offset[0], y + offset[1]); });
        if (numAdjacent < 4) {
          accessible.emplace_back(std::array{x, y});
        }
      }
    }
  }
  return accessible;
}

uint64_t Day4::runPart2(const DataT& input) {
  uint64_t accessible = 0;

  std::vector<Slot> mutableSlots = input.slots;

  auto grid = std::mdspan<Slot, std::dextents<int64_t, 2>>(mutableSlots.data(), input.width, input.height);

  std::vector<std::array<int64_t, 2>> toPrune;
  do {
    toPrune.clear();
    toPrune = findAccessible(grid);
    accessible += toPrune.size();

    for (const auto& loc : toPrune) {
      grid[loc[0], loc[1]].occupied = false;
    }
  } while (!toPrune.empty());

  return accessible;
}
