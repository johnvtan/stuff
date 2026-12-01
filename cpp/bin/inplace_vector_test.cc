#include "jvt/inplace_vector.h"
#include "jvt/testing/exception_test.h"
#include "jvt/testing/sft.h"
#include "jvt/testing/throw_on.h"
#include <cassert>
#include <iostream>

using jvt::test::Sft;
using jvt::test::ThrowOn;

template <size_t Capacity>
using TrackedVector = jvt::InplaceVector<Sft::Tracked, Capacity>;

template <size_t Capacity>
using UniqueTrackedVector = std::unique_ptr<TrackedVector<Capacity>>;

template <size_t Capacity>
UniqueTrackedVector<Capacity> CreateUniqueTrackedVector() {
  return std::make_unique<TrackedVector<Capacity>>();
}

struct TrackedThrower {
  // throw on is first so that the throws happen before any tracking
  // functionality is done. if this throws, then tracked is never
  // constructed/destructed. if it were the other order, then tracked would be
  // constructed before the throw, then destructed after the throw.
  ThrowOn throw_on;
  Sft::Tracked tracked;
};

template <size_t Capacity>
using ThrowOnVector = jvt::InplaceVector<TrackedThrower, Capacity>;

template <size_t Capacity>
using UniqueThrowOnVector = std::unique_ptr<ThrowOnVector<Capacity>>;

template <size_t Capacity>
UniqueThrowOnVector<Capacity> CreateUniqueThrowOnVector() {
  return std::make_unique<ThrowOnVector<Capacity>>();
}

int main(void) {
  {
    // basic
    jvt::InplaceVector<int, 3> v;
    for (int i = 0; i < 3; i++) {
      v.push_back(i);
    }

    assert(v.back() == 2);
    assert(v.size() == 3);
    assert(v.full());
    assert(!v.empty());

    for (int i = 0; i < 3; i++) {
      assert(v[i] == i);
    }

    while (!v.empty()) {
      v.pop_back();
    }

    assert(v.empty());
    assert(!v.full());
  }

  {
    // push_back/pop_back
    Sft tracker;
    UniqueTrackedVector<4> v = CreateUniqueTrackedVector<4>();
    for (int i = 0; i < 3; i++) {
      v->push_back(tracker.Create());
    }
    assert(tracker.move_construct == 3);

    // destructor for temps
    assert(tracker.destructor == 3);

    tracker.Reset();
    for (int i = 0; i < 3; i++) {
      v->pop_back();
    }
    assert(tracker == Sft{.destructor = 3});

    // reset explicit construct count to show emplace uses that constructor
    // directly.
    tracker.Reset();
    for (int i = 0; i < 3; i++) {
      v->emplace_back(&tracker);
    }
    assert(tracker == Sft{.explicit_construct = 3});

    tracker.Reset();
    v.reset();
    assert(tracker == Sft{.destructor = 3});
  }

  {
    Sft tracker;
    {
      auto v1 = CreateUniqueTrackedVector<3>();
      for (int i = 0; i < 3; i++) {
        v1->emplace_back(&tracker);
      }
      assert(tracker == Sft{.explicit_construct = 3});

      tracker.Reset();

      // move constructor
      TrackedVector<3> v2 = std::move(*v1);
      v1.reset();
      assert(tracker.move_construct == 3);

      // handle moved-from items destructor
      assert(tracker.destructor == 3);

      // copy constructor
      tracker.Reset();
      TrackedVector<3> v3 = v2;
      assert(tracker == Sft{.copy_construct = 3});
    }
    assert(tracker.destructor == 6);
  }

  {
    // move assign
    Sft tracker;
    auto v1 = CreateUniqueTrackedVector<3>();
    for (int i = 0; i < 3; i++) {
      v1->emplace_back(&tracker);
    }
    assert(tracker == Sft{.explicit_construct = 3});

    tracker.Reset();
    auto v2 = CreateUniqueTrackedVector<3>();
    assert(tracker == Sft{});
    *v2 = std::move(*v1);
    assert(tracker == Sft{.move_construct = 3});

    tracker.Reset();
    v1.reset();
    assert(tracker == Sft{.destructor = 3});

    tracker.Reset();
    v2.reset();
    assert(tracker == Sft{.destructor = 3});
  }

  {
    // copy assign
    Sft tracker;
    auto v1 = CreateUniqueTrackedVector<3>();
    for (int i = 0; i < 3; i++) {
      v1->emplace_back(&tracker);
    }
    assert(tracker == Sft{.explicit_construct = 3});

    tracker.Reset();
    auto v2 = CreateUniqueTrackedVector<3>();
    assert(tracker == Sft{});
    *v2 = *v1;
    assert(tracker == Sft{.copy_construct = 3});

    tracker.Reset();
    v1.reset();
    assert(tracker == Sft{.destructor = 3});

    tracker.Reset();
    v2.reset();
    assert(tracker == Sft{.destructor = 3});
  }

  {
    // copy construct
    Sft tracker;
    auto v1 = CreateUniqueTrackedVector<3>();
    for (int i = 0; i < 3; i++) {
      v1->emplace_back(&tracker);
    }
    assert(tracker == Sft{.explicit_construct = 3});

    tracker.Reset();
    auto v2 = *v1;
    assert(tracker == Sft{.copy_construct = 3});

    tracker.Reset();
    v1.reset();
    assert(tracker == Sft{.destructor = 3});
  }

  //
  // exception tests
  //
  {
    // throw on copy constructor
    Sft tracker;
    auto v = CreateUniqueThrowOnVector<3>();
    v->emplace_back(ThrowOn::Cfg{}, tracker.Create());
    v->emplace_back(ThrowOn::Cfg{.copy_construct = true}, tracker.Create());
    v->emplace_back(ThrowOn::Cfg{}, tracker.Create());
    tracker.Reset();

    EXPECT_RUNTIME_ERROR(auto v2 = *v);
    assert(tracker.destructor == 1);
    assert(tracker.copy_construct == 1);

    // copying 2nd element in v throws; what state is v in?
    assert(v->size() == 3);
    tracker.Reset();
    v.reset();
    assert(tracker == Sft{.destructor = 3});
  }
  {
    // throw on move constructor
    Sft tracker;
    auto v = CreateUniqueThrowOnVector<3>();
    v->emplace_back(ThrowOn::Cfg{}, tracker.Create());
    v->emplace_back(ThrowOn::Cfg{.move_construct = true}, tracker.Create());
    v->emplace_back(ThrowOn::Cfg{}, tracker.Create());
    tracker.Reset();

    EXPECT_RUNTIME_ERROR(auto v2 = std::move(*v));
    assert(tracker.destructor == 1);
    assert(tracker.move_construct == 1);

    // copying 2nd element in v throws; what state is v in?
    assert(v->size() == 3);
    tracker.Reset();
    v.reset();
    assert(tracker == Sft{.destructor = 3});
  }

  std::cout << "all done\n";
  return 0;
}
