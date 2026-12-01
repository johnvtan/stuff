#include "jvt/node_trie.h"

namespace jvt {

NodeTrie NodeTrie::Create(const std::vector<std::string> &matches) {
  NodeTrie trie = {};
  for (int i = 0; i < static_cast<int>(matches.size()); ++i) {
    trie.Insert(matches[i], i);
  }
  return trie;
}

void NodeTrie::Insert(std::string_view s, int match_index) {
  Node *curr = head_;
  for (char c : s) {
    std::optional<Node *> &next = curr->next.get(c);
    if (!next.has_value()) {
      auto new_next = std::make_unique<Node>();
      storage_.push_back(std::move(new_next));
      next.emplace(storage_.back().get());
    }

    curr = *next;
    assert(curr != nullptr);
  }
  curr->matches.push_back(match_index);
}

void NodeTrie::PrefixSearch(std::string_view full_haystack, int start,
                            std::vector<std::vector<int>> &matches) {
  std::string_view haystack = full_haystack.substr(start);

  Node *curr = head_;
  for (char c : haystack) {
    if (c < 'a' || c > 'z') {
      // search stops at invalid character
      break;
    }
    std::optional<Node *> &next = curr->next.get(c);
    if (!next.has_value()) {
      break;
    }

    curr = *next;
    assert(curr != nullptr);
    for (int match_index : curr->matches) {
      matches[match_index].push_back(start);
    }
  }
}

} // namespace jvt
