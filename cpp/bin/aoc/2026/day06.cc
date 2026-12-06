#include <cassert>
#include <iostream>
#include <jvt/iter/line_iterator.h>
#include <jvt/string.h>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using Graph = std::unordered_map<int64_t, std::unordered_set<int64_t>>;

class Grid {
public:
  struct Coord {
    size_t row;
    size_t col;
  };

  explicit Grid(Graph g) : graph_(std::move(g)) { FillGrid(); }

  std::vector<std::vector<int64_t>> &get() { return grid_; }

  Coord get_coord(int64_t node) { return node_coords_[node]; }

private:
  void FillGrid() {
    std::vector<int64_t> &first_row = grid_.emplace_back();

    // Pick any corner to be (0, 0).
    int64_t corner = FindAnyCorner();
    first_row.push_back(corner);
    node_coords_[corner] = {0, 0};

    std::unordered_set<int64_t> seen;
    seen.insert(corner);

    // pick first edge, it's arbitrary.
    int64_t edge_node = *graph_[corner].begin();
    size_t curr_col = 1;

    // Traverse along an edge to another corner. This edge is defined as row 0.
    while (true) {
      assert(!seen.contains(edge_node));
      seen.insert(edge_node);
      first_row.push_back(edge_node);
      node_coords_[edge_node] = {0, curr_col};

      auto next_it = std::find_if(graph_[edge_node].begin(),
                                  graph_[edge_node].end(), [&](int64_t neigh) {
                                    return !seen.contains(neigh) &&
                                           graph_[neigh].size() == 3;
                                  });

      if (next_it == graph_[edge_node].end()) {
        // found next corner, first row should be completely filled.
        break;
      }

      edge_node = *next_it;
    }

    // then find last corner
    auto corner_it = std::find_if(
        graph_[edge_node].begin(), graph_[edge_node].end(), [&](int64_t neigh) {
          return !seen.contains(neigh) && graph_[neigh].size() == 2;
        });
    assert(corner_it != graph_[edge_node].end());
    first_row.push_back(*corner_it);
    seen.insert(*corner_it);

    const size_t N = first_row.size();

    // now do the rest of the rows.
    for (size_t row = 1; row < N; ++row) {
      grid_.emplace_back();
      grid_.back().resize(N);
      assert(grid_.size() == row + 1);

      const size_t prev_row = row - 1;
      for (size_t col = 0; col < N; ++col) {
        int64_t above = grid_[prev_row][col];
        auto node_it =
            std::find_if(graph_[above].begin(), graph_[above].end(),
                         [&](int64_t neigh) { return !seen.contains(neigh); });
        assert(node_it != graph_[above].end());

        int64_t curr_node = *node_it;
        seen.insert(curr_node);
        UpdateNode(curr_node, {row, col});
      }
    }

    std::println("actual grid size: {}x{}", grid_.size(), grid_[N - 1].size());
  }

  int64_t FindAnyCorner() {
    for (auto &[node, neighs] : graph_) {
      if (neighs.size() == 2) {
        return node;
      }
    }
    assert(false);
  }

  void UpdateNode(int64_t node, Coord coord) {
    grid_[coord.row][coord.col] = node;
    node_coords_[node] = coord;
  }

  Graph graph_;
  std::vector<std::vector<int64_t>> grid_;
  std::unordered_map<int64_t, Coord> node_coords_;
};

Graph ParseInput() {
  Graph g;
  for (const auto &line : jvt::iter::LineIterator(std::cin)) {
    auto split = jvt::string::split(line.get(), "-");
    int64_t node = jvt::string::to_number<int64_t>(split[0]);

    auto neighbors = jvt::string::split(split[1], ",") |
                     std::views::transform([](const std::string &s) {
                       return jvt::string::to_number<int64_t>(s);
                     });

    for (int64_t neigh : neighbors) {
      g[node].insert(neigh);
      g[neigh].insert(node);
    }
  }

  return g;
}

int main() {
  Graph graph = ParseInput();
  Grid grid(graph);

  size_t N = grid.get().size();
  size_t midpoint = N / 2;
  std::println("part 1: {}", grid.get()[midpoint][midpoint]);

  // just flip it every way and see which one looks right lol
  std::println("(1: {},{}), (2: {},{}), (3: {},{}), (2026: {}, {})",
               grid.get_coord(1).col + 20, grid.get_coord(1).row - 6,
               grid.get_coord(2).col + 20, grid.get_coord(2).row - 6,
               grid.get_coord(3).col + 20, grid.get_coord(3).row - 6,
               grid.get_coord(2026).col + 20, grid.get_coord(2026).row - 6);
  std::println("(1: {},{}), (2: {},{}), (3: {},{}), (2026: {}, {})",
               N - grid.get_coord(1).col + 31, grid.get_coord(1).row - 6,
               N - grid.get_coord(2).col + 31, grid.get_coord(2).row - 6,
               N - grid.get_coord(3).col + 31, grid.get_coord(3).row - 6,
               N - grid.get_coord(2026).col + 31, grid.get_coord(2026).row - 6);
  std::println("(1: {},{}), (2: {},{}), (3: {},{}), (2026: {}, {})",
               grid.get_coord(1).col + 20, N - grid.get_coord(1).row + 25,
               grid.get_coord(2).col + 20, N - grid.get_coord(2).row + 25,
               grid.get_coord(3).col + 20, N - grid.get_coord(3).row + 25,
               grid.get_coord(2026).col + 20,
               N - grid.get_coord(2026).row + 25);
  std::println("(1: {},{}), (2: {},{}), (3: {},{}), (2026: {}, {})",
               N - grid.get_coord(1).col + 33, N - grid.get_coord(1).row + 25,
               N - grid.get_coord(2).col + 33, N - grid.get_coord(2).row + 25,
               N - grid.get_coord(3).col + 33, N - grid.get_coord(3).row + 25,
               N - grid.get_coord(2026).col + 33,
               N - grid.get_coord(2026).row + 25);

  return 0;
}
