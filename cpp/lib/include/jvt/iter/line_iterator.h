#include <ranges>
#include <string>
#include <vector>

namespace jvt::iter {

class Line {
public:
  friend std::istream &operator>>(std::istream &is, Line &line) {
    return std::getline(is, line.get());
  }
  const std::string &get() const { return data_; }
  std::string &get() { return data_; }

private:
  std::string data_;
};

class LineIterator : public std::ranges::istream_view<Line> {
  using Base = std::ranges::istream_view<Line>;

public:
  using Base::Base;
  std::string first() { return (*begin()).get(); }
  std::vector<std::string> collect() {
    return *this | std::views::transform([](jvt::iter::Line &line) {
      return line.get();
    }) | std::ranges::to<std::vector>();
  }
};

} // namespace jvt::iter
