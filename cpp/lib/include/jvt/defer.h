#pragma once

#include "jvt/concepts.h"
#include <utility>

namespace jvt {

// Class to defer an action until the end of the scope.
template <typename Action>
  requires NullaryFn<Action>
struct DeferredAction {
  explicit DeferredAction(Action &&action) : action_(std::move(action)) {}
  ~DeferredAction() {
    if (should_run_) {
      action_();
    }
  }

  void Cancel() { should_run_ = false; }

  // Not copyable
  DeferredAction(const DeferredAction &) = delete;
  DeferredAction &operator=(const DeferredAction &) = delete;

  // movable
  DeferredAction(DeferredAction &&) = default;
  DeferredAction &operator=(DeferredAction &&) = default;

private:
  Action action_;
  bool should_run_ = true;
};

template <typename Action> auto defer(Action &&action) {
  return DeferredAction<Action>(std::move(action));
}

} // namespace jvt
