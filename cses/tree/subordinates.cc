#include <iostream>
#include <vector>
#include <queue>

int main(void) {
  int n = 0;
  std::cin >> n;

  std::vector<int> parents(n+1);
  std::vector<int> children(n+1);
  parents[0] = -1;

  for (int i = 2; i <= n; i++) {
    int sup = -1;
    std::cin >> sup;
    parents[i] = sup;
    children[sup]++;
  }

  std::queue<int> leaves;
  for (int i = 1; i <= n; i++) {
    if (children[i] == 0) {
      leaves.push(i);
    }
  }

  std::vector<int> cumulative_subs(n+1);
  while (!leaves.empty()) {
    int i = leaves.front();
    leaves.pop();
    int parent = parents[i];
    cumulative_subs[parent] += cumulative_subs[i] + 1;
    if (--children[parent] == 0) {
      leaves.push(parent);
    }
  }

  for (int i = 1; i <= n; i++) {
    std::cout << cumulative_subs[i] << " ";
  }
  std::cout << std::endl;
}
