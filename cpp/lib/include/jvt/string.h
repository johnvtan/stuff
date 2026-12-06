#include <charconv>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace jvt::string {

inline std::vector<std::string> split(std::string_view s,
                                      std::string_view delim) {
  std::vector<std::string> ret;
  for (const auto part : std::views::split(s, delim)) {
    ret.push_back(std::string(std::string_view(part)));
  }
  return ret;
}

template <typename NumericType> NumericType to_number(std::string_view s) {
  NumericType n;
  std::from_chars(s.begin(), s.end(), n);
  return n;
}

} // namespace jvt::string
