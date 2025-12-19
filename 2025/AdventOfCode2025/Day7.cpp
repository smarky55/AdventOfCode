#include "Day7.h"

#include <mdspan>

static Day7 s_day;

Day7::DataT Day7::parseInput(const std::string& input) {
  Grid grid{.width = 0, .height = 0};

  bool gotWidth = false;
  for (const char c : input) {
    switch (c) {
      case '\n': {
        gotWidth = true;
        grid.height++;
        break;
      }
      case '.': {
        grid.cells.emplace_back(CellType::empty);
        break;
      }
      case 'S': {
        grid.cells.emplace_back(CellType::beam, 1);
        break;
      }
      case '^': {
        grid.cells.emplace_back(CellType::splitter);
        break;
      }
    }
    if (!gotWidth) {
      grid.width++;
    }
  }

  return grid;
}

uint64_t Day7::runPart1(const DataT& input) {
  Grid myGrid = input;
  auto cells =
      std::mdspan<Cell, std::dextents<int64_t, 2>, std::layout_left>(myGrid.cells.data(), myGrid.width, myGrid.height);

  uint64_t nsplits = 0;

  auto makeBeam = [](CellType& cell) {
    if (cell == CellType::empty) {
      cell = CellType::beam;
    }
  };

  for (int64_t row = 0; row < myGrid.height - 1; row++) {
    for (int64_t column = 0; column < myGrid.width; column++) {
      if (cells[column, row].type == CellType::beam) {
        switch (cells[column, row + 1].type) {
          case CellType::empty: {
            makeBeam(cells[column, row + 1].type);
            break;
          }
          case CellType::splitter: {
            makeBeam(cells[column - 1, row + 1].type);
            makeBeam(cells[column + 1, row + 1].type);
            nsplits++;
            break;
          }
        }
      }
    }
  }

  return nsplits;
}

static void propagateBeam(auto& cells, const Cell& parent, int64_t column, int64_t row) {
  Cell& propagateTo = cells[column, row];
  if (propagateTo.type != CellType::splitter) {
    propagateTo.type = CellType::beam;
    propagateTo.timelines += parent.timelines;
  } else {
    propagateBeam(cells, parent, column - 1, row);
    propagateBeam(cells, parent, column + 1, row);
  }
};

uint64_t Day7::runPart2(const DataT& input) {
  Grid myGrid = input;
  auto cells =
      std::mdspan<Cell, std::dextents<int64_t, 2>, std::layout_left>(myGrid.cells.data(), myGrid.width, myGrid.height);

  for (int64_t row = 0; row < myGrid.height - 1; row++) {
    for (int64_t column = 0; column < myGrid.width; column++) {
      if (cells[column, row].type == CellType::beam) {
        propagateBeam(cells, cells[column, row], column, row + 1);
      }
    }
  }

  uint64_t numTimelines = 0;
  for (int64_t column = 0; column < myGrid.width; column++) {
    const Cell& cell = cells[column, myGrid.height - 1];
    if (cell.type == CellType::beam) {
      numTimelines += cell.timelines;
    }
  }

  return numTimelines;
}