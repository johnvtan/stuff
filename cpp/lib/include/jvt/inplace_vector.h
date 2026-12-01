#pragma once

#include <cstddef>
#include <jvt/defer.h>
#include <jvt/internal/macros.h>
#include <memory>
#include <utility>

namespace jvt {

// Dynamically array with contiguous inplace storage and bounded capacity.
template <typename T, size_t Capacity> class InplaceVector {
public:
  InplaceVector() noexcept = default;
  ~InplaceVector() noexcept(noexcept(DestructItems())) { DestructItems(); }

  // copy constructor -- need to handle exception safety
  InplaceVector(const InplaceVector &other) noexcept(
      std::is_nothrow_copy_constructible_v<T> && noexcept(DestructItems()))
    requires std::is_copy_constructible_v<T>
  {
    // cleanup if copy construction throws
    // this cleanup guard is needed because this's destructor won't run if the
    // constructor throws, so it's the constructor's job to cleanup after
    // itself.
    auto cleanup = defer([this]() { DestructItems(); });
    // copy every element in other
    for (size_t i = 0; i < other.size(); i++) {
      unsafe_emplace_back(other[i]);
    }
    cleanup.Cancel();
  }

  // If T's move constructor throws, then this will have the basic exception
  // guarantee. The currently constructed inplace vector will be empty. other
  // will contain N items, but some may be moved from.
  InplaceVector(InplaceVector &&other) noexcept(
      std::is_nothrow_move_constructible_v<T> && noexcept(DestructItems()))
    requires std::is_move_constructible_v<T>
  {
    // If any move operation fails, cleanup the items
    auto cleanup = defer([&]() {
      DestructItems();
      // Don't touch the remaining items in other, which will be destroyed in
      // other's destructor. Note the moved from items in other should be safely
      // destructed as well.
    });
    for (size_t i = 0; i < other.size(); i++) {
      unsafe_emplace_back(std::move(other[i]));
    }
    // Don't touch other's index, because we need to run the moved-from object's
    // destructors, I think (?)
    cleanup.Cancel();
  }

  // copy assign, note each copy operation on the underlying items
  // can throw!
  InplaceVector &operator=(const InplaceVector &other) noexcept(
      std::is_nothrow_copy_constructible_v<T> && noexcept(DestructItems()))
    requires std::is_copy_constructible_v<T>
  {
    if (this != &other) {
      // Destroy all old items.
      DestructItems();

      // Then copy them all over.
      for (size_t i = 0; i < other.size(); i++) {
        unsafe_emplace_back(other[i]);
      }
    }
    return *this;
  }

  // move assign
  InplaceVector &operator=(InplaceVector &&other) noexcept(
      std::is_nothrow_move_constructible_v<T> && noexcept(DestructItems()))
    requires std::is_move_constructible_v<T>
  {
    if (this != &other) {
      DestructItems();
      for (size_t i = 0; i < other.size(); i++) {
        unsafe_emplace_back(std::move(other[i]));
      }
    }
    return *this;
  }

  // Throws if full
  template <typename U> void push_back(U &&value) {
    emplace_back(std::forward<U>(value));
  }

  // Throws if full
  template <typename... Args> void emplace_back(Args &&...args) {
    CHECK(!full(), "can't add item when full");
    unsafe_emplace_back(std::forward<Args>(args)...);
  }

  void pop_back() {
    CHECK(!empty(), "can't pop when empty");
    std::destroy_at(CurrentItem());
    --next_index_;
  }

  T &back() {
    CHECK(!empty(), "can't back when empty");
    return *CurrentItem();
  }

  const T &back() const {
    CHECK(!empty(), "can't back when empty");
    return *CurrentItem();
  }

  T &operator[](size_t index) {
    CHECK(index < next_index_, "out of range");
    return *ItemAt(index);
  }

  const T &operator[](size_t index) const {
    CHECK(index < next_index_, "out of range");
    return *ItemAt(index);
  }

  size_t size() const noexcept { return next_index_; }

  constexpr size_t capacity() const noexcept { return Capacity; }

  bool full() const noexcept { return next_index_ == capacity(); }

  bool empty() const noexcept { return next_index_ == 0; }

private:
  template <typename... Args>
  void unsafe_emplace_back(Args &&...args) noexcept(
      std::is_nothrow_constructible_v<T, Args...>) {
    std::construct_at(ItemAt(next_index_), std::forward<Args>(args)...);
    next_index_++;
  }

  // assumes index <= Capacity
  std::byte *ItemStorageAt(size_t index) noexcept {
    const size_t byte_index = index * sizeof(T);
    return &storage_[byte_index];
  }

  // assumes index <= Capacity
  const std::byte *ItemStorageAt(size_t index) const noexcept {
    const size_t byte_index = index * sizeof(T);
    return &storage_[byte_index];
  }

  const T *ItemAt(size_t index) const noexcept {
    return reinterpret_cast<const T *>(ItemStorageAt(index));
  }

  T *ItemAt(size_t index) noexcept {
    return reinterpret_cast<T *>(ItemStorageAt(index));
  }

  T *CurrentItem() noexcept { return ItemAt(next_index_ - 1); }

  const T *CurrentItem() const noexcept { return ItemAt(next_index_ - 1); }

  void DestructItems() noexcept(std::is_nothrow_destructible_v<T>) {
    for (size_t i = 0; i < next_index_; i++) {
      std::destroy_at(ItemAt(i));
    }
    next_index_ = 0;
  }

  // Align storage_ to multiples of T to ensure T is properly aligned
  alignas(T) std::byte storage_[sizeof(T) * Capacity];
  size_t next_index_ = 0;
};

} // namespace jvt
