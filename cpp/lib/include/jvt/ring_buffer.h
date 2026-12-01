#pragma once

#include <atomic>
#include <cassert>
#include <cstddef>
#include <optional>
#include <utility>
#include <new>
#include <jvt/internal/macros.h>

namespace jvt {

// A lock free SPSC ring buffer.
template <typename T, size_t N> class RingBuffer {
public:
  template <typename U>
  bool try_push(U &&val) { 
    return try_emplace(std::forward<U>(val)); 
  }

  template <typename... Args>
  bool try_emplace(Args &&...args) {
    // relaxed because only the producer thread modifies write_, so there's
    // no need to use any stronger memory ordering.
    const size_t write_counter = write_.load(std::memory_order::relaxed);

    // read counter uses acquire semantics because the consumer (in a different
    // thread) updates the read pointer with release semantics (in pop).
    const size_t read_counter = read_.load(std::memory_order::acquire);
    if (Full(read_counter, write_counter)) {
      return false;
    }

    const size_t write_index = write_counter % N;
    T *storage = GetItemAt(write_index);
    new (storage) T(std::forward<Args>(args)...);

    // use release to publish new element to readers (acquired in pop)
    const size_t next_write = write_counter + 1;
    write_.store(next_write, std::memory_order::release);
    return true;
  }

  std::optional<T> try_pop() {
    const size_t read_counter = read_.load(std::memory_order::relaxed);

    // acquire because producer thread (push/emplace) update write_ with release
    // semantics.
    const size_t write_counter = write_.load(std::memory_order::acquire);

    // Don't use empty() because that only uses relaxed semantics.
    if (SizeFromCounters(read_counter, write_counter) == 0) {
      return {};
    }

    const size_t read_index = read_counter % N;
    T* item = GetItemAt(read_index);
    std::optional<T> ret(std::in_place, std::move(*item));
    item->~T();

    const size_t next_read = read_counter + 1;
    read_.store(next_read, std::memory_order::release);
    return ret;
  }

  size_t size() {
    const size_t write_counter = write_.load(std::memory_order::relaxed);
    const size_t read_counter = read_.load(std::memory_order::relaxed);
    return SizeFromCounters(read_counter, write_counter);
  }

  bool empty() const {
    return read_.load(std::memory_order::relaxed) ==
           write_.load(std::memory_order::relaxed);
  }

  constexpr size_t capacity() const {
    return N;
  }

private:
  static bool Full(size_t read_counter, size_t write_counter) {
    return SizeFromCounters(read_counter, write_counter) == N;
  }

  static size_t SizeFromCounters(size_t read_counter, size_t write_counter) {
    // note: this should still work even after wrapping around
    // and unsigned integer wraparound is well-defined.
    // TODO: this requires enforcing a power of 2 N
    // the alternative is uing N+1 
    assert(write_counter - read_counter <= N);
    return write_counter - read_counter;
  }

  T *GetItemAt(size_t n) {
    assert(n < N);
    const size_t byte_index = n * sizeof(T);
    std::byte *byte_ptr = &storage_[byte_index];
    return reinterpret_cast<T *>(byte_ptr);
  }

  alignas(T) std::byte storage_[N * sizeof(T)];
  std::atomic<size_t> read_ = 0;
  std::atomic<size_t> write_ = 0;
};

} // namespace jvt
