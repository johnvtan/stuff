#include "jvt/concepts.h"

int main(void) {
  {
    auto nullary = []() {};
    static_assert(jvt::NullaryFn<decltype(nullary)>);

    auto has_arg = [](int) {};
    static_assert(!jvt::NullaryFn<decltype(has_arg)>);

    auto has_ret = []() { return 1; };
    static_assert(!jvt::NullaryFn<decltype(has_ret)>);

    auto has_both = [](int) { return 0; };
    static_assert(!jvt::NullaryFn<decltype(has_both)>);
  }

  return 0;
}
