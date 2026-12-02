#include "jvt/iter/line_iterator.h"
#include <array>
#include <cassert>
#include <iostream>
#include <string_view>
#include <unordered_map>

class DistanceLookup {
public:
  static constexpr std::string_view kWaypointOrder = "roygbv";
  static constexpr size_t kNumWaypoints = kWaypointOrder.size();

  DistanceLookup() {
    for (char waypoint : kWaypointOrder) {
      size_t idx = ToIndex(waypoint);
      lookup_[idx][idx] = kNumWaypoints;

      for (size_t off = 1; off < kNumWaypoints; ++off) {
        size_t neigh = (idx + off) % kNumWaypoints;
        lookup_[idx][neigh] = off;
      }
    }
  }

  size_t FindDistance(char from, char to) {
    return lookup_[ToIndex(from)][ToIndex(to)];
  }

private:
  size_t ToIndex(char c) {
    switch (c) {
    case 'r':
      return 0;
    case 'o':
      return 1;
    case 'y':
      return 2;
    case 'g':
      return 3;
    case 'b':
      return 4;
    case 'v':
      return 5;
    default:
      assert(false);
    }
  }
  using Row = std::array<size_t, kNumWaypoints>;
  std::array<Row, kNumWaypoints> lookup_;
};

int main() {
  std::string input = jvt::iter::LineIterator(std::cin).first();

  DistanceLookup dist_lookup;

  {
    // part 1
    size_t total_distance = 0;
    char curr_pos = 'r';
    for (auto next_pos : input) {
      total_distance += dist_lookup.FindDistance(curr_pos, next_pos);
      curr_pos = next_pos;
    }

    std::cout << "part 1: " << total_distance << std::endl;
  }
  {
    // part 2
    std::unordered_map<char, size_t> counts(DistanceLookup::kNumWaypoints);
    for (auto wp : input) {
      ++counts[wp];
    }

    static constexpr std::string_view kDesiredOrder = "rvbgyo";
    size_t total_distance = 0;
    size_t transition = 6;

    for (auto wp : kDesiredOrder) {
      if (counts[wp] == 0) {
        --transition;
        continue;
      }

      total_distance += transition;
      // assume max distance, e.g. r->r
      total_distance += ((counts[wp] - 1) * 6);
      transition = 5;
    }

    std::cout << "part 2: " << total_distance << std::endl;
  }

  return 0;
}
