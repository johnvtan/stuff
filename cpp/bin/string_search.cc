#include "jvt/node_trie.h"
#include <cassert>
#include <chrono>
#include <iostream>
#include <string>
#include <vector>

using SearchResults = std::vector<std::vector<int>>;

// Problem:
// Given a list of potential matches (needles) and a larger string (haystack)
// Find *all* matches (indices where matches start).
//
// Returns a vector<vector<int>> which has the same size as |needles| that
// contains the list of indices where each match starts.
SearchResults SearchString(const std::vector<std::string> &needles,
                           std::string_view haystack) {
  jvt::NodeTrie trie = jvt::NodeTrie::Create(needles);
  SearchResults results(needles.size());
  for (size_t start = 0; start < haystack.size(); ++start) {
    trie.PrefixSearch(haystack, start, results);
  }
  return results;
}

void StressTest() {
  // Haystack: 100,000 'a's
  const std::string haystack(100000, 'a');

  std::cout << "stress test start\n";
  // Needles: lengths 1..100, each all 'a's
  std::vector<std::string> needles;
  for (int len = 1; len <= 1000; ++len) {
    needles.push_back(std::string(len, 'a'));
  }

  const auto start = std::chrono::high_resolution_clock::now();
  const auto result = SearchString(needles, haystack);
  const auto end = std::chrono::high_resolution_clock::now();

  std::cout << "Elapsed: "
            << std::chrono::duration_cast<std::chrono::milliseconds>(end -
                                                                     start)
                   .count()
            << " ms\n";
  bool ok = true;
  for (size_t i = 0; i < needles.size(); ++i) {
    const size_t expected = haystack.size() - needles[i].size() + 1;
    const auto &matches = result[i];
    if (matches.size() != expected) {
      std::cerr << "Mismatch for needle length " << needles[i].size()
                << ": got " << result[i].size() << ", expected " << expected
                << "\n";
      ok = false;
    }
    for (size_t j = 0; j < matches.size(); ++j) {
      if (matches[j] != static_cast<int>(j)) {
        std::cerr << "Index mismatch for needle length " << needles[i].size()
                  << " at position " << j << ": got " << matches[j]
                  << ", expected " << j << "\n";
        ok = false;
        break;
      }
    }
  }

  assert(ok);
}

int main(void) {
  {
    auto res = SearchString({"he", "she", "his", "hers"}, "ahishers");
    const SearchResults expected = {{4}, {3}, {1}, {4}};
    assert(res == expected);
  }
  {
    auto res = SearchString({"apple", "banana"}, "bing bong");
    const SearchResults expected = {{}, {}};
    assert(res == expected);
  }
  {
    auto res = SearchString({"a", "aa", "aaa", "aaaa"}, "aaaa");
    SearchResults expected = {{0, 1, 2, 3}, {0, 1, 2}, {0, 1}, {0}};
    assert(res == expected);
  }
  {
    auto res = SearchString({"a", "ba", "cba", "dcba"}, "dcba");
    SearchResults expected = {{3}, {2}, {1}, {0}};
    assert(res == expected);
  }
  {
    auto res = SearchString({}, "a");
    SearchResults expected = {};
    assert(res == expected);
  }
  {
    auto res = SearchString({"a"}, "");
    SearchResults expected = {{}};
    assert(res == expected);
  }
  {
    // duplicate needle
    auto res = SearchString({"ab", "ab"}, "bab");
    SearchResults expected = {{1}, {1}};
    assert(res == expected);
  }
  {
    // needle longer than haystack
    auto res = SearchString({"abc"}, "ab");
    SearchResults expected = {{}};
    assert(res == expected);
  }
  {
    auto res = SearchString({"ab"}, "abcabcabc");
    SearchResults expected = {{0, 3, 6}};
    assert(res == expected);
  }
  {
    auto res = SearchString({"cat", "car", "cart"}, "cart");
    SearchResults expected = {{}, {0}, {0}};
    assert(res == expected);
  }
  {
    auto res = SearchString({"ab", "abcd"}, "eabcdefgh");
    SearchResults expected = {{1}, {1}};
    assert(res == expected);
  }
  StressTest();

  std::cout << "done!\n";
}
