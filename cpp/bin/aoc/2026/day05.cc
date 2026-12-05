#include <algorithm>
#include <cassert>
#include <charconv>
#include <numeric>
#include <print>
#include <queue>
#include <stdint.h>
#include <string>
#include <unordered_map>
#include <unordered_set>

using ButtonOp = int64_t (*)(int64_t);
using MicrowaveButtons = std::unordered_map<std::string, ButtonOp>;

MicrowaveButtons TestButtons() {
  return {
      {"9", [](int64_t val) { return (val * 10) + 9; }},
      {"/2", [](int64_t val) { return val / 2; }},
      {"*9", [](int64_t val) { return val * 9; }},
      {"1->9",
       [](int64_t val) {
         auto replaced = std::to_string(val);
         std::ranges::replace(replaced, '1', '9');
         std::from_chars(replaced.data(), replaced.data() + replaced.size(),
                         val);
         return val;
       }},
      {"oct",
       [](int64_t val) {
         std::string oct = std::format("{:o}", val);
         std::from_chars(oct.data(), oct.data() + oct.size(), val);
         return val;
       }},
      {"bksp", [](int64_t val) { return val / 10; }},
  };
}

MicrowaveButtons RealButtons() {
  return {
      {"/2", [](int64_t val) { return val / 2; }},
      {"0->1",
       [](int64_t val) {
         auto replaced = std::to_string(val);
         std::ranges::replace(replaced, '0', '1');
         std::from_chars(replaced.data(), replaced.data() + replaced.size(),
                         val);
         return val;
       }},

      {"1->9",
       [](int64_t val) {
         auto replaced = std::to_string(val);
         std::ranges::replace(replaced, '1', '9');
         std::from_chars(replaced.data(), replaced.data() + replaced.size(),
                         val);
         return val;
       }},
      {"bksp", [](int64_t val) { return val / 10; }},
      {"*5", [](int64_t val) { return val * 5; }},
      {"2", [](int64_t val) { return (val * 10) + 2; }},
      {"9", [](int64_t val) { return (val * 10) + 9; }},
      {"*8", [](int64_t val) { return val * 8; }},
      {"oct",
       [](int64_t val) {
         std::string oct = std::format("{:o}", val);
         std::from_chars(oct.data(), oct.data() + oct.size(), val);
         return val;
       }},
  };
}

std::unordered_set<int64_t> FindReachable(const MicrowaveButtons &buttons,
                                          int n) {
  std::unordered_set<int64_t> reached;
  struct Path {
    int64_t val = 0;
    int64_t count = 0;
  };
  std::queue<Path> to_search;
  to_search.push(Path{0, 0});
  while (!to_search.empty()) {
    Path path = to_search.front();
    to_search.pop();
    reached.insert(path.val);
    if (path.count == n) {
      continue;
    }

    for (auto &[_, op] : buttons) {
      to_search.push(Path{
          .val = op(path.val),
          .count = path.count + 1,
      });
    }
  }
  return reached;
}

std::unordered_set<int64_t> FindReachable2(const MicrowaveButtons &buttons) {
  std::unordered_set<int64_t> reached;
  std::queue<int64_t> to_search;
  to_search.push(0);
  while (!to_search.empty()) {
    int64_t val = to_search.front();
    to_search.pop();
    assert(reached.contains(val) || val == 0);
    for (auto &[_, op] : buttons) {
      int64_t new_val = op(val);
      if (new_val >= 10000) {
        continue;
      }
      if (reached.contains(new_val)) {
        continue;
      }
      to_search.push(new_val);
      reached.insert(new_val);
    }
  }
  return reached;
}

int main() {
  auto reachable = FindReachable(RealButtons(), 3);
  std::println("part 1: {}",
               std::accumulate(reachable.begin(), reachable.end(), 0));
  auto reachable2 = FindReachable2(RealButtons());
  std::println("part 2: {}",
               std::accumulate(reachable2.begin(), reachable2.end(), 0));
  return 0;
}
