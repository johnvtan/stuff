#pragma once

#include <jvt/internal/macros.h>

#include <algorithm>

#include <cstddef>

namespace jvt {

class Buffer {
public:
  explicit Buffer(size_t size) : size_(size) { data_ = new int[size_]; }

  ~Buffer() { delete[] data_; }

  Buffer(const Buffer &other) {
    size_ = other.size_;
    data_ = new int[size_];
    std::copy(other.data_, other.data_ + other.size_, data_);
  }

  Buffer(Buffer &&other) {
    // temp copy for self move
    size_t size = other.size_;
    int *data = other.data_;
    other.size_ = 0;
    other.data_ = nullptr;
    size_ = size;
    data_ = data;
  }

  // copy and swap
  Buffer &operator=(const Buffer &other) {
    Buffer copy = other;
    swap(*this, copy);
    return *this;
  }

  friend void swap(Buffer &lhs, Buffer &rhs) noexcept {
    size_t size = rhs.size_;
    int *data = rhs.data_;

    rhs.size_ = lhs.size_;
    rhs.data_ = lhs.data_;

    lhs.size_ = size;
    rhs.data_ = data;
  }

  Buffer &operator=(Buffer &&other) {
    if (this == &other) {
      return *this;
    }

    delete[] data_;

    size_ = other.size_;
    data_ = other.data_;
    other.size_ = 0;
    other.data_ = nullptr;
    return *this;
  }

  size_t size() const { return size_; }

  int &operator[](size_t i) {
    CHECK(i < size_, "invalid index");
    return data_[i];
  }
  const int &operator[](size_t i) const {
    CHECK(i < size_, "invalid index");
    return data_[i];
  }

private:
  size_t size_;
  int *data_;
};

} // namespace jvt
