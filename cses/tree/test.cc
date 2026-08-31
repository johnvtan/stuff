#include <vector>
template <typename T>
class Queue {
  public:
    explicit Queue(size_t capacity) : storage_(capacity + 1) {}
    void push(const T& value) {
      if (full()) {
        throw std::runtime_error("can't push when full");
      }
      storage_[write_] = value;
      write_  = (write_ + 1) % storage_.size();
    }

    void push(T&& value) {
      if (full()) {
        throw std::runtime_error("can't push when full");
      }

      storage_[write_] = std::move(value);
      write_  = (write_ + 1) % storage_.size();
    }

    T& front() {
      if (empty()) {
        throw std::runtime_error("can't get front when empty");
      }
      return storage_[read_];
    }

    const T& front() const {
      if (empty()) {
        throw std::runtime_error("can't get front when empty");
      }
      return storage_[read_];
    }

    void pop() {
      if (empty()) {
        throw std::runtime_error("can't pop when empty");
      }

      read_ = (read_ + 1) % storage_.size();
    }

    bool empty() const {
      return read_ == write_;
    }

    size_t size() const {
      if (write_ >= read_) {
        return write_ - read_;
      }

      return write_ + (storage_.size() - read_);
    }
  private:

    bool full() const {
      return (write_ + 1) % storage_.size() == read_;
    }

    std::vector<T> storage_;
    size_t read_ = 0;
    size_t write_ = 0;
};
