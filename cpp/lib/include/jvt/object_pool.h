#pragma once

#include "jvt/defer.h"
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace jvt {

template <typename T, size_t Capacity> class ObjectPool {
  using Entry = union {
    alignas(T) std::array<std::byte, sizeof(T)> storage;

    // if beyond Capacity, then nothing else in free list.
    size_t next_free;
  };

public:
  ObjectPool() {
    for (size_t i = 0; i < Capacity; ++i) {
      auto &e = entries_[i];
      e.next_free = i + 1;
    }
  }

  ~ObjectPool() { DestroyAllocatedObjects(); }

  // Copy constructor
  ObjectPool(const ObjectPool &other) = delete;
  ObjectPool &operator=(const ObjectPool &other) = delete;
  ObjectPool(ObjectPool &&other) = delete;
  ObjectPool &operator=(ObjectPool &&other) = delete;

  // Allocate an object in the pool. Returns a pointer to the object if
  // create succeeds, nullptr otherwise.
  template <typename... Args> T *Create(Args &&...args) {
    // First, do something like:
    // size_t free_head = free_head_.compare_exchange(free_head_.next);
    // To take ownership of free_head.

    if (!IsValidIndex(free_head_)) {
      return nullptr;
    }

    Entry &entry = entries_[free_head_];
    const size_t new_head = entry.next_free;

    // If construction fails, storage may be modified, so we need to reset the
    // storage.
    auto cleanup_on_throw = jvt::defer([&]() {
      entry.next_free = new_head;
      // If construction fails, we'll probably want to atomically put the
      // allocated head onto the free list.
    });

    // try to construct with placement new
    new (entry.storage.data()) T(std::forward<Args>(args)...);

    cleanup_on_throw.Cancel();

    // update this atomically
    free_head_ = new_head;
    ++allocated_;
    return reinterpret_cast<T *>(entry.storage.data());
  }

  // Destroy an object allocated in the pool.
  //
  // If |obj| does not belong to this object pool, or |obj| was already
  // destroyed, behavior is undefined.
  void Destroy(T *obj) {
    if (!IsValidPointer(obj)) {
      return;
    }

    assert(allocated_ > 0);
    obj->~T();

    Entry *entry = reinterpret_cast<Entry *>(obj);
    const size_t new_head = entry - entries_.data();

    entry->next_free = free_head_;
    free_head_ = new_head;
    --allocated_;
  }

  // Returns the number of allocated items.
  size_t size() const {
    assert(allocated_ <= Capacity);
    return allocated_;
  }

  constexpr size_t capacity() const { return Capacity; }

private:
  std::array<bool, Capacity> GetFreeBitmask() const {
    std::array<bool, Capacity> is_free = {};
    for (size_t i = free_head_; IsValidIndex(i); i = entries_[i].next_free) {
      is_free[i] = true;
    }
    return is_free;
  }
  void DestroyAllocatedObjects() {
    std::array<bool, Capacity> is_free = GetFreeBitmask();
    for (size_t i = 0; i < Capacity; ++i) {
      if (!is_free[i]) {
        reinterpret_cast<T *>(entries_[i].storage.data())->~T();
      }
    }
  }

  bool IsValidIndex(size_t index) const { return index < capacity(); }

  bool IsValidPointer(const T *obj_as_t) const {
    if (obj_as_t == nullptr) {
      return false;
    }

    const std::uintptr_t obj = reinterpret_cast<std::uintptr_t>(obj_as_t);
    const std::uintptr_t begin =
        reinterpret_cast<std::uintptr_t>(entries_.data());
    const std::uintptr_t end =
        reinterpret_cast<std::uintptr_t>(entries_.data() + entries_.size());

    if (obj < begin || obj >= end) {
      return false;
    }

    return ((obj - begin) % sizeof(Entry)) == 0;
  }

  std::array<Entry, Capacity> entries_;
  size_t free_head_{0};
  size_t allocated_{0};
};

} // namespace jvt
