#pragma once

#include <array>
#include <cassert>
#include <memory>
#include <optional>
#include <string>
#include <type_traits>
#include <vector>

namespace jvt {

// Lookup only for lowercase chars
template <typename T>
  requires(std::is_default_constructible_v<T>)
class AlphabetMap {
  static constexpr size_t kAlphabetSize = 26;

public:
  void put(char c, const T &val) {
    const size_t index = CharToIndex(c);
    lookup_[index] = val;
  }
  void put(char c, T &&val) {
    const size_t index = CharToIndex(c);
    lookup_[index] = std::move(val);
  }

  std::optional<T> &get(char c) { return lookup_[CharToIndex(c)]; }
  const std::optional<T> &get(char c) const { return lookup_[CharToIndex(c)]; }

private:
  static bool IsValidChar(char c) { return c >= 'a' && c <= 'z'; }

  size_t CharToIndex(char c) {
    assert(IsValidChar(c));
    return c - 'a';
  }

  std::array<std::optional<T>, kAlphabetSize> lookup_ = {};
};

// Prefix tree to search strings
//
// Usage:
//
// // Create a trie using an initializer list with possible matches.
// NodeTrie t = {"the", "end"};
//
//
class NodeTrie {
  struct Node {
    AlphabetMap<Node *> next;
    std::vector<int> matches = {};
  };

public:
  NodeTrie() {
    // create the head.
    auto head = std::make_unique<Node>();
    storage_.push_back(std::move(head));
    head_ = storage_.back().get();
  }

  static NodeTrie Create(const std::vector<std::string> &matches);

  // Insert a string into the trie.
  void Insert(std::string_view s, int match_index);

  // Perform prefix search and update |matches| in-place.
  void PrefixSearch(std::string_view full_haystack, int start,
                    std::vector<std::vector<int>> &matches);

private:
  std::vector<std::unique_ptr<Node>> storage_;
  Node *head_;
};

} // namespace jvt
