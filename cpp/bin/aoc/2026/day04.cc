#include <assert.h>
#include <iostream>
#include <ranges>
#include <vector>

#include "jvt/iter/line_iterator.h"

bool IsValidPatternSize(const std::string &barcode, size_t pattern_size) {
  std::string pattern(pattern_size, '?');
  for (size_t pattern_idx = 0; pattern_idx < pattern_size; ++pattern_idx) {
    for (size_t i = pattern_idx; i < barcode.size(); i += pattern_size) {
      if (pattern[pattern_idx] != '?' && barcode[i] != '?' &&
          pattern[pattern_idx] != barcode[i]) {
        return false;
      }
      if (pattern[pattern_idx] == '?') {
        pattern[pattern_idx] = barcode[i];
      }

      assert(pattern[pattern_idx] == barcode[i] || barcode[i] == '?');
    }
  }

  return true;
}

size_t FindShortestRepeatingPattern(const std::string &barcode) {
  for (size_t pattern_size = 1; pattern_size < barcode.size(); ++pattern_size) {
    if (IsValidPatternSize(barcode, pattern_size)) {
      return pattern_size;
    }
  }

  return barcode.size();
}

size_t CalculateMinimumInstructions(const std::vector<std::string> &lines) {
  size_t total = 0;
  for (const std::string &line : lines) {
    total += FindShortestRepeatingPattern(line);
  }
  return total;
}

int main() {
  std::vector<std::string> lines = jvt::iter::LineIterator(std::cin).collect();
  std::println("part 1: {}", CalculateMinimumInstructions(lines));

  std::string joined = lines | std::views::join |
                       std::views::filter([](char c) { return c != '\n'; }) |
                       std::ranges::to<std::string>();

  std::println("part 2: {}", FindShortestRepeatingPattern(joined));
  return 0;
}
