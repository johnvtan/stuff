#include <iostream>
#include <vector>
#include <array>

using Graph = std::vector<std::vector<int>>;

struct Result {
  int single;
  int closed;
};

Result MaxDistanceFrom(const Graph& g, int node, int from) {
  Result r{};
  std::array<int, 2> top_two = {0, 0};
  for (int child : g[node]) {
    if (child == from) {
      continue;
    }

    Result child_res = MaxDistanceFrom(g, child, node);
    r.closed = std::max(child_res.closed, r.closed);
    child_res.single++;
    r.single = std::max(child_res.single, r.single);
    if (child_res.single > top_two[1]) {
      if (child_res.single > top_two[0]) {
        top_two[1] = top_two[0];
        top_two[0] = child_res.single;
      } else {
        top_two[1] = child_res.single;
      }
      // std::cout << "node " << node << " from " << from << " child " << child << ", top 2 = " << top_two[0] << ", " << top_two[1] << std::endl;
    }
  }

  // std::cout << "node " << node << ", top 2 = " << top_two[0] << ", " << top_two[1] << std::endl;

  if (top_two[1] > 0) {
    r.closed = std::max(top_two[0] + top_two[1], r.closed);
  }
  return r;
}

int main(void) {
  int n{};
  std::cin >> n;

  Graph graph(n+1);
  for (int i = 1; i < n; i++) {
    int a{}, b{};
    std::cin >> a >> b;
    graph[a].push_back(b);
    graph[b].push_back(a);
  }

  Result r = MaxDistanceFrom(graph, 1, -1);
  std::cout << std::max(r.single, r.closed) << std::endl;
}
