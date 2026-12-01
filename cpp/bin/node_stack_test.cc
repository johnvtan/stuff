#include "jvt/node_stack.h"
#include "jvt/testing/exception_test.h"
#include "jvt/testing/sft.h"
#include "jvt/testing/test_allocator.h"
#include "jvt/testing/throw_on.h"
#include <cassert>
#include <iostream>

using jvt::test::AllocTracker;
using jvt::test::Sft;
using jvt::test::TestAllocator;
using jvt::test::ThrowOn;

int main(void) {
  {
    jvt::NodeStack<int> s;
    for (int i = 0; i < 10; i++) {
      s.push(i);
    }

    int expected = 9;
    while (!s.empty()) {
      assert(s.top() == expected--);
      s.pop();
    }
    assert(s.empty());
  }
  {
    jvt::NodeStack<int> s;
    for (int i = 0; i < 10; i++) {
      s.push(i);
    }

    auto s2 = std::move(s);

    int expected = 9;
    while (!s2.empty()) {
      assert(s2.top() == expected--);
      s2.pop();
    }
    assert(s2.empty());
  }
  {
    jvt::NodeStack<int> s;
    for (int i = 0; i < 10; i++) {
      s.push(i);
    }

    auto s2 = s;

    int expected = 9;
    while (!s2.empty()) {
      assert(s2.top() == expected--);
      s2.pop();
    }
    assert(s2.empty());
  }

  {
    // emplace test
    struct Value {
      Value(int a, int b, int c, int d) : a(a), b(b), c(c), d(d) {}
      int a, b, c, d;
    };

    jvt::NodeStack<Value> s;
    s.emplace(1, 2, 3, 4);
    Value &top = s.top();
    assert(top.a == 1 && top.b == 2 && top.c == 3 && top.d == 4);
  }

  {
    // move push and pop
    Sft tracker;
    jvt::NodeStack<Sft::Tracked> s;
    s.push(tracker.Create());
    s.push(tracker.Create());
    assert(tracker.move_construct == 2);
    assert(tracker.destructor == 2);

    tracker.Reset();
    s.pop();
    assert(tracker.destructor == 1);

    s.pop();
    assert(tracker.destructor == 2);
  }

  {
    // copy push and pop
    Sft tracker;
    jvt::NodeStack<Sft::Tracked> s;
    auto t1 = tracker.Create();
    tracker.Reset();

    s.push(t1);
    s.push(t1);
    assert(tracker.copy_construct == 2);
    tracker.Reset();
    s.pop();
    assert(tracker.destructor == 1);

    s.pop();
    assert(tracker.destructor == 2);
  }

  {
    // throw on emplace
    AllocTracker tr;
    TestAllocator<ThrowOn> alloc(&tr);
    jvt::NodeStack<ThrowOn, decltype(alloc)> s{alloc};
    EXPECT_RUNTIME_ERROR(s.emplace(ThrowOn::Cfg{.constructor = true}));
    assert(s.empty());
    assert(tr.allocate_counts == 1);
    assert(tr.deallocate_counts == 1);
  }

  {
    // throw on emplace nonempty
    AllocTracker tr;
    TestAllocator<ThrowOn> alloc(&tr);
    jvt::NodeStack<ThrowOn, decltype(alloc)> s{alloc};

    s.emplace();
    s.emplace();
    EXPECT_RUNTIME_ERROR(s.emplace(ThrowOn::Cfg{.constructor = true}));
    assert(!s.empty());
    assert(tr.allocate_counts == 3);
    assert(tr.deallocate_counts == 1);
  }

  {
    // destructor destructs up properly
    AllocTracker alloc_tr;
    TestAllocator<Sft::Tracked> alloc(&alloc_tr);
    Sft sft;
    {
      jvt::NodeStack<Sft::Tracked, decltype(alloc)> s{alloc};
      s.emplace(&sft);
      s.emplace(&sft);

      // drop s, expect all destructors to run
    }

    assert(alloc_tr.allocate_counts == 2);
    assert(sft.explicit_construct == 2);

    assert(alloc_tr.deallocate_counts == 2);
    assert(sft.destructor == 2);
  }

  {
    // move constructor
    AllocTracker alloc_tr;
    TestAllocator<Sft::Tracked> alloc(&alloc_tr);
    Sft sft;
    {
      jvt::NodeStack<Sft::Tracked, decltype(alloc)> s{alloc};
      s.emplace(&sft);
      s.emplace(&sft);
      assert(sft.explicit_construct == 2);
      sft.Reset();

      auto s2 = std::move(s);
      assert(s.empty());
      assert(!s2.empty());
      assert(s2.size_slow() == 2);
      assert(alloc_tr.deallocate_counts == 0);
      assert(sft.destructor == 0);

      // We don't move element by element, we simply swap the pointer.
      assert(sft.move_construct == 0);
    }

    assert(alloc_tr.allocate_counts == 2);
    assert(alloc_tr.deallocate_counts == 2);
  }
  {
    // move assign
    AllocTracker alloc_tr;
    TestAllocator<Sft::Tracked> alloc(&alloc_tr);
    Sft sft;
    {
      jvt::NodeStack<Sft::Tracked, decltype(alloc)> s{alloc};
      s.emplace(&sft);
      s.emplace(&sft);
      assert(sft.explicit_construct == 2);
      sft.Reset();

      decltype(s) s2{alloc};
      s2.emplace(&sft);
      assert(sft.explicit_construct == 1);
      sft.Reset();

      s2 = std::move(s);
      assert(s.empty());
      assert(!s2.empty());
      assert(s2.size_slow() == 2);

      assert(sft.destructor == 1);
      assert(alloc_tr.deallocate_counts == 1);

      // don't move element by element, just swap pointer
      assert(sft.move_construct == 0);
    }

    assert(alloc_tr.allocate_counts == 3);
    assert(alloc_tr.deallocate_counts == 3);
  }
  {
    // copy assign
    AllocTracker alloc_tr;
    TestAllocator<Sft::Tracked> alloc(&alloc_tr);
    Sft sft;
    {
      jvt::NodeStack<Sft::Tracked, decltype(alloc)> s{alloc};
      s.emplace(&sft);
      s.emplace(&sft);
      assert(sft.explicit_construct == 2);
      sft.Reset();

      decltype(s) s2{alloc};
      s2.emplace(&sft);
      assert(sft.explicit_construct == 1);
      sft.Reset();

      s2 = s;
      assert(!s.empty());
      assert(!s2.empty());
      assert(s2.size_slow() == s.size_slow());

      // drop original stuff in s2
      assert(sft.destructor == 1);
      assert(alloc_tr.deallocate_counts == 1);

      // copy both elements in s to s2
      assert(sft.copy_construct == 2);
    }

    assert(alloc_tr.allocate_counts == 5);
    assert(alloc_tr.deallocate_counts == 5);
  }

  {
    // copy construct
    AllocTracker alloc_tr;
    TestAllocator<Sft::Tracked> alloc(&alloc_tr);
    Sft sft;
    {
      jvt::NodeStack<Sft::Tracked, decltype(alloc)> s{alloc};
      s.emplace(&sft);
      s.emplace(&sft);
      assert(sft.explicit_construct == 2);
      sft.Reset();

      auto s2 = s;
      assert(!s.empty());
      assert(!s2.empty());
      assert(s2.size_slow() == s.size_slow());

      // copy both elements in s to s2
      assert(sft == Sft{.copy_construct = 2});
    }

    assert(alloc_tr.allocate_counts == 4);
    assert(alloc_tr.deallocate_counts == 4);
  }

  std::cout << "all done\n";

  return 0;
}
