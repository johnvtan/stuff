#include "jvt/iter/line_iterator.h"
#include <iostream>
#include <vector>

using Row = std::vector<bool>;
using Grid = std::vector<Row>;

Grid ParseGrid() {
  jvt::iter::LineIterator line_iter(std::cin);
  Grid grid;
  for (const auto &line : line_iter) {
    grid.emplace_back();
    Row &row = grid.back();
    for (char c : line.get()) {
      if (c == '#') {
        row.push_back(true);
      } else {
        row.push_back(false);
      }
    }
  }
  return grid;
}

// possible alternative: track edges, then find matching edges
size_t CountSquares(const Grid &g) {
  const size_t max_square = std::min(g.size(), g[0].size());
  size_t square_count = 0;
  for (size_t square = 1; square < max_square; ++square) {
    for (size_t top = 0; top < max_square - square; ++top) {
      const size_t bottom = top + square;
      for (size_t left = 0; left < max_square - square; ++left) {
        const size_t right = left + square;
        if (g[top][left] && g[top][right] && g[bottom][left] &&
            g[bottom][right]) {
          ++square_count;
        }
      }
    }
  }

  return square_count;
}

size_t CountRotatedSquares(const Grid &g) {
  const size_t max_square = std::min(g.size(), g[0].size());
  size_t square_count = 0;
  for (size_t square = 2; square < max_square; ++square) {
    for (size_t top = 0; top < max_square - square; ++top) {
      const size_t bottom = top + square;
      for (size_t left = 0; left < max_square - square; ++left) {
        const size_t right = left + square;
        for (size_t rot = 1; rot < square; ++rot) {
          if (g[top][left + rot] && g[top + rot][right] &&
              g[bottom - rot][left] && g[bottom][right - rot]) {
            ++square_count;
          }
        }
      }
    }
  }

  return square_count;
}

int main() {
  Grid g = ParseGrid();
  std::println("grid is {}x{}", g.size(), g[0].size());
  size_t aligned_squares = CountSquares(g);
  std::println("part 1: {}", aligned_squares);
  std::println("part 2: {}", aligned_squares + CountRotatedSquares(g));
  return 0;
}
