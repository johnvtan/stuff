#include <iostream>
#include <assert.h>
#include <algorithm>

void TwoKnights(int64_t k) {
  for (int64_t i = 1; i <= k; i++) {
    int64_t num_attacking = 4 * (i - 1) * (i - 2);
    int64_t i_2 = i*i;
    int64_t num_positions = i_2 * (i_2 - 1) / 2;
    std::cout << num_positions - num_attacking << std::endl;
  }
}

int main(void) {
  int64_t n;
  std::cin >> n;

  TwoKnights(n);

  return 0;
}
