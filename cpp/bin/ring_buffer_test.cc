#include "jvt/ring_buffer.h"
#include <iostream>
#include <thread>

int main(void) {
  {
    jvt::RingBuffer<int, 1> rb;
    assert(rb.capacity() == 1);
    assert(rb.empty());
    assert(rb.size() == 0);

    assert(rb.try_push(1));
    assert(rb.size() == 1);
    assert(rb.try_pop() == 1);

    assert(rb.empty());
    assert(rb.size() == 0);
  }

  {
    jvt::RingBuffer<int, 5> rb;
    for (int i = 0; i < 5; i++) {
      assert(rb.try_push(i));
    }

    assert(!rb.try_push(10));
    assert(!rb.empty());
    assert(rb.size() == 5);

    for (int i = 0; i < 5; i++) {
      assert(rb.try_pop() == i);
    }
    assert(!rb.try_pop().has_value());
    assert(rb.empty());
    assert(rb.size() == 0);
    assert(rb.capacity() == 5);
  }

  {
    // TODO: replace this with larger object and try to reproduce an
    // issue where using only relaxed memory orderings fails.
    std::cout << "int thread test start\n";
    const auto start = std::chrono::high_resolution_clock::now();
    jvt::RingBuffer<int, 1024> rb;
    static constexpr size_t kNumItems = 100000000;
    size_t yield_count = 0;
    auto producer = std::thread([&]() {
        for (size_t i = 0; i < kNumItems; ++i) {
          while (!rb.try_push(i)) {
            ++yield_count;
            std::this_thread::yield();
          }
        }
    });

    size_t pop_count = 0;
    auto consumer = std::thread([&]() {
        for (size_t i = 0; i < kNumItems; ++i) {
          std::optional<int> val = {};
          while (!val.has_value()) {
            ++pop_count;
            val = rb.try_pop();
          }
          assert(val == i);
        }
    });

    producer.join();
    consumer.join();
    const auto end = std::chrono::high_resolution_clock::now();
    std::cout << "int thread test done\n";
    std::cout << "Elapsed: "
            << std::chrono::duration_cast<std::chrono::milliseconds>(end -
                                                                     start)
                   .count()
            << " ms\n";
    std::cout << "producer yield count: " << yield_count << std::endl;
    std::cout << "consumer retry count " << pop_count - kNumItems << std::endl;
  }

  // TODO:
  //  - exception safety tests
  //  - move/copy constructor + tests
  //  - concurrent stress test that actually repros an issue

  std::cout << "Tests pass\n";
  return 0;
}
