#include <iostream>
#include <vector>
#include <unordered_map>

using Graph = std::vector<std::vector<int>>;

std::pair<int, int> MaxMatching(const Graph& g, int root, int from) {
  // without root is probably just summing max(with_child, without_child)
  int without_root = 0;

  std::unordered_map<int, std::pair<int, int>> children_matching(g[root].size());
  for (int child : g[root]) {
    if (child == from) {
      continue;
    }
    auto [with_child, without_child] = MaxMatching(g, child, root);
    without_root += std::max(with_child, without_child);
    children_matching[child] = {with_child, without_child};
  }

  int with_root = 0;
  for (auto& [_, value] : children_matching) {
    auto [with_child, without_child] = value;
    int removed = without_root - std::max(with_child, without_child);
    with_root = std::max(with_root, 1 + without_child + removed);
  }
  return {with_root, without_root};
}

int main(void) {
  int n{};
  std::cin >> n;

  // need to turn undirected edges into a tree
  Graph graph(n+1);
  for (int i = 0; i < n - 1; i++) {
    int a{}, b{};
    std::cin >> a >> b;
    graph[a].push_back(b);
    graph[b].push_back(a);
  }

  constexpr int root = 1;

  auto matching = MaxMatching(graph, root, -1);
  std::cout << std::max(matching.first, matching.second) << std::endl;
}
