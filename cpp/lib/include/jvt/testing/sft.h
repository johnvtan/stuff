#pragma once

#include <cstddef>

namespace jvt::test {

// Special function tracker to count destructors, explicit constructs, move/copy
// construct/assignment.
struct Sft {
  struct Tracked {
    explicit Tracked(Sft *tr) : tracker_(tr) { tracker_->explicit_construct++; }

    ~Tracked() {
      if (tracker_) {
        tracker_->destructor++;
      }
    }

    Tracked(Tracked &&other) {
      other.tracker_->move_construct++;
      tracker_ = other.tracker_;
    }

    Tracked(const Tracked &other) {
      other.tracker_->copy_construct++;
      tracker_ = other.tracker_;
    }

    Tracked &operator=(const Tracked &other) {
      tracker_ = other.tracker_;
      tracker_->copy_assign++;
      return *this;
    }

    Tracked &operator=(Tracked &&other) {
      // dont mess with other so that it can track destructor counts
      tracker_ = other.tracker_;
      tracker_->move_assign++;
      return *this;
    }

    Sft *tracker_ = nullptr;
  };

  Tracked Create() { return Tracked(this); }

  void Reset() {
    explicit_construct = 0;
    move_construct = 0;
    move_assign = 0;
    copy_construct = 0;
    copy_assign = 0;
    destructor = 0;
  }

  bool operator==(const Sft &other) const = default;

  size_t explicit_construct = 0;
  size_t move_construct = 0;
  size_t move_assign = 0;
  size_t copy_construct = 0;
  size_t copy_assign = 0;
  size_t destructor = 0;
};

} // namespace jvt::test
