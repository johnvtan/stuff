#include <iostream>
#include <sstream>
#include <vector>
#include <type_traits>
#include <algorithm>

template <typename T>
  requires(std::is_integral_v<T>)
std::vector<T> ParseLine() {
  std::string line;
  std::getline(std::cin, line);

  std::stringstream ss(line);
  std::vector<int> nums;
  int x;
  while (ss >> x) {
    nums.push_back(x);
  }
  return nums;
}

int main(void) {
  std::vector<int> first_line = ParseLine<int>();
  int num_applicants = first_line[0];
  int num_apts = first_line[1];
  int max_diff = first_line[2];

  std::vector<int> desired = ParseLine<int>();
  std::vector<int> actual = ParseLine<int>();

  std::sort(desired.begin(), desired.end(), std::greater{});
  std::sort(actual.begin(), actual.end(), std::greater{});

  // start from the greatest desired and fulfill it down the line.
  auto actual_it = actual.begin();
  int successful = 0;
  for (int applicant : desired) {
    // advance to first apt that could fit the next applicant.
    actual_it = std::find_if(actual_it, actual.end(), [&](int apt_size) {
        return apt_size <= applicant + max_diff;
    });

    if (actual_it == actual.end()) {
      break;
    }

    if (*actual_it <= applicant + max_diff && *actual_it >= applicant - max_diff) {
      ++successful;
      ++actual_it;
    }
  }

  std::cout << successful << std::endl;

  return 0;

}
