#include <iostream>
#include <stdint.h>
#include <vector>

int main(void) {
  uint64_t n;
  std::cin >> n;
  std::vector<uint64_t> nums(n);

  uint64_t last = 0;
  uint64_t moves = 0;
  for (uint64_t i = 0; i < n; i++) {
    uint64_t curr;
    std::cin >> curr;

    if (last > curr && i > 0) {
      moves += last - curr;
    }
    last = std::max(last, curr);
  }

  std::cout << moves << std::endl;
  return 0;
}
