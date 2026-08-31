#include <iostream>
#include <stdint.h>
#include <string>

int main(void) {
  std::string input{};
  std::getline(std::cin, input);

  uint64_t max_reps = 1;
  uint64_t curr_reps = 1;
  for (uint64_t i = 1; i < input.size(); i++) {
    if (input[i] == input[i-1]) {
      curr_reps++;
    } else {
      max_reps = std::max(max_reps, curr_reps);
      curr_reps = 1;
    }
  }

  std::cout << std::max(max_reps,curr_reps) << std::endl;
  return 0;
}
