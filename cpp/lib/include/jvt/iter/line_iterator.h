#include <ranges>
#include <string>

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

using LineIterator = std::ranges::istream_view<Line>;

} // namespace jvt::iter
