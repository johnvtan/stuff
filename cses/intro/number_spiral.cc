#include <iostream>
#include <stdint.h>

int main(void) {
  uint64_t n;
  std::cin >> n;

  while (n--) {
    uint64_t row, col;
    std::cin >> row >> col;

    uint64_t start, jump;
    bool inc = false;
    if (row > col) {
      // evens are square numbers, odds are square + 1
      start = row % 2 == 0 ? row * row : (row-1) * (row-1) + 1;
      jump = col - 1;
      inc = row % 2 != 0;
    } else {
      // odds are square numbers, even are square + 1
      start = col % 2 == 0 ? (col - 1) * (col - 1) + 1 : col * col;
      jump = row - 1;
      inc = col % 2 == 0;
    }

    uint64_t res = inc ? start + jump : start - jump;
    std::cout << res << std::endl;
  }

  return 0;
}
