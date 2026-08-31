#include <iostream>
#include <vector>
#include <assert.h>
#include <array>
#include <unordered_set>

using Graph = std::vector<std::unordered_set<int>>;
constexpr int kUnvisited = -2;
constexpr int kVisiting = -1;

struct TopTwo {
  explicit TopTwo(int first) : arr{first, 0} {}

  // returns true if this is the top value
  bool TryInsert(int val) {
    if (val > arr[0]) {
      arr[1] = arr[0];
      arr[0] = val;
      return true;
    }

    if (val > arr[1]) {
      arr[1] = val;
    }
    return false;
  }

  int first() const { return arr[0]; }
  int second() const { return arr[1]; }

  std::array<int, 2> arr;
};

void MaxDist(const Graph& g, const std::vector<int>& heights, std::vector<int>& max_dists, int node, int from_parent) {
  //std::cout << "MaxDist at " << node << " from_parent = " << from_parent << std::endl;
  assert(max_dists[node] == kUnvisited);

  // can only go down or up
  max_dists[node] = std::max(from_parent, heights[node]);

  TopTwo top_two(from_parent + 1);
  int tallest_child = -1;
  for (int child : g[node]) {
    if (max_dists[child] == kUnvisited) {
      //std::cout << "\tusing child " << child << std::endl;
      if (top_two.TryInsert(heights[child] + 2)) {
        //std::cout << "\ttallest child!" << std::endl;
        tallest_child = child;
      }
    }
  }

  //std::cout << "\ttop_two is " << top_two.first() << ", " << top_two.second() << std::endl;

  for (int child : g[node]) {
    if (max_dists[child] == kUnvisited) {
      MaxDist(g, heights, max_dists, child,
              child == tallest_child ? top_two.second() : top_two.first());
    }
  }
}

void CalculateHeights(const Graph& g, int node, std::vector<int>& heights) {
  assert(heights[node] == kUnvisited);
  int height = 0;

  heights[node] = kVisiting;
  for (int child : g[node]) {
    ////std::cout/g << child << std::endl;
    if (heights[child] == kUnvisited) {
      CalculateHeights(g, child, heights);
      assert(heights[child] >= 0);
      height = std::max(height, heights[child] + 1);
    }
  }

  assert(height >= 0);
  heights[node] = height;

  // //std::cout << "height at " << node << " is " << height << std::endl;
}

int main(void) {
  int n;
  std::cin >> n;
  if (n == 1) {
    std::cout << "0\n";
    return 0;
  }

  ////std::cout/g << "N = " << n << std::endl;
  n++;

  Graph g(n);
  // parse graph from input
  for (int i = 0; i < n; i++) {
    int a, b;
    std::cin >> a >> b;
    ////std::cout/g << "i = " << i << " " << a << " " << b << std::endl;
    g[a].insert(b);
    ////std::cout/g << "huh\n";
    g[b].insert(a);
    ////std::cout/g << "huh2\n";
  }

  ////std::cout/g << "calculate heights" << std::endl;
  std::vector<int> heights(n, kUnvisited);
  CalculateHeights(g, 1, heights);

  std::vector<int> max_dists(n, kUnvisited);

  // arbitrarily pick 0 as the root
  MaxDist(g, heights, max_dists, 1, 0);

  // print out max_dists
  for (int i = 1; i < n; i++) {
    std::cout << max_dists[i] << " ";
  }

  std::cout << std::endl;
  return 0;
}
