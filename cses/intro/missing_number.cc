#include <iostream>
#include <stdint.h>
#include <vector>
#include <assert.h>

int main(void) {
  uint64_t n;
  std::cin >> n;

  std::vector<bool> seen(n, false);
  n--;

  while (n--) {
    uint64_t curr;
    std::cin >> curr;
    seen[curr - 1] = true;
  }

  for (size_t i = 0; i < seen.size(); i++) {
    if (!seen[i]) {
      std::cout << i+1 << std::endl;
      return 0;
    }
  }
  assert(false);
}
