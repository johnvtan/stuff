#include "jvt/object_pool.h"
#include <cassert>
#include <iostream>

int main(void) {
  {
    jvt::ObjectPool<int, 1> pool;
    assert(pool.capacity() == 1);
    assert(pool.size() == 0);

    int *i = pool.Create(1234);
    assert(i != nullptr);
    assert(*i == 1234);
    assert(pool.size() == 1);

    assert(pool.Create(3456) == nullptr);

    pool.Destroy(i);
    assert(pool.size() == 0);

    int *i2 = pool.Create(789);
    assert(i2 != nullptr);
    assert(*i2 == 789);
    assert(pool.size() == 1);

    pool.Destroy(i);
    assert(pool.size() == 0);
  }
  {
    jvt::ObjectPool<int, 4> pool;
    auto *a = pool.Create(1);
    auto *b = pool.Create(2);
    [[maybe_unused]] auto *c = pool.Create(3);

    pool.Destroy(b);

    auto *d = pool.Create(4);

    pool.Destroy(a);
    pool.Destroy(d);
  }

  std::cout << "all done\n";
  return 0;
}
