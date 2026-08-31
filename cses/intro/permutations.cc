#include <stdint.h>
#include <iostream>

int main(void) {
  uint64_t n;
  std::cin >> n;

  if (n == 2 || n == 3) {
    std::cout << "NO SOLUTION\n";
    return 0;
  }

  for (uint64_t i = 2; i <= n; i += 2) {
    std::cout << i << " ";
  }

  for (uint64_t i = 1; i <= n; i += 2) {
    std::cout << i << " ";
  }

  std::cout << std::endl;
  return 0;
}
