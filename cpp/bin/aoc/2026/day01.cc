#include "jvt/iter/line_iterator.h"
#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>

int main(void) {
  std::unordered_map<size_t, size_t> counts;
  for (const auto &line : jvt::iter::LineIterator(std::cin)) {
    int val = std::stoi(line.get());
    ++counts[val];
  }

  std::vector<std::pair<size_t, size_t>> vec(counts.begin(), counts.end());

  std::sort(vec.begin(), vec.end(), [](const auto &lhs, const auto &rhs) {
    return lhs.second > rhs.second;
  });

  std::cout << "part 1: " << vec[0].first * vec[1].first * vec[2].first
            << std::endl;

  auto size = vec.size();
  std::cout << "part 2: "
            << vec[size - 1].first * vec[size - 2].first * vec[size - 3].first
            << std::endl;
  return 0;
}
