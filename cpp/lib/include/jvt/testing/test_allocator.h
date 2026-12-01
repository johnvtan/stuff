#pragma once

#include <memory>

namespace jvt::test {

struct AllocTracker {
  size_t allocate_counts = 0;
  size_t deallocate_counts = 0;
};

// Simple test allocator to track allocs and deallocs
template <typename T> struct TestAllocator {
  using value_type = T;

  explicit TestAllocator(AllocTracker *tr) : tr_(tr) {}

  // allows rebind
  template <typename U>
  TestAllocator(const TestAllocator<U> &other) : tr_(other.tr_) {}

  [[nodiscard]] T *allocate(size_t n) {
    ++tr_->allocate_counts;
    return alloc_.allocate(n);
  }

  void deallocate(T *ptr, size_t n) {
    ++tr_->deallocate_counts;
    alloc_.deallocate(ptr, n);
  }

  AllocTracker *tr_;
  std::allocator<T> alloc_;
};
} // namespace jvt::test
