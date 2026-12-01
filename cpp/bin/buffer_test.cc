#include "jvt/buffer.h"
#include "jvt/testing/throw_on.h"
#include <cassert>

using jvt::test::ThrowOn;
int main() {
  constexpr size_t kSize = 32;
  jvt::Buffer b(kSize);
  assert(b.size() == kSize);

  for (int i = 0; i < kSize; i++) {
    b[i] = i + 1;
  }

  for (int i = 0; i < kSize; i++) {
    assert(b[i] == i + 1);
  }

  jvt::Buffer b2 = b;
  assert(b2.size() == kSize);
  assert(b.size() == kSize);
  for (int i = 0; i < kSize; i++) {
    assert(b2[i] == i + 1);
  }

  b2 = std::move(b2);
  assert(b2.size() == kSize);
  for (int i = 0; i < kSize; i++) {
    assert(b2[i] == i + 1);
  }

  jvt::Buffer b3(std::move(b2));
  assert(b2.size() == 0);
  for (int i = 0; i < kSize; i++) {
    assert(b3[i] == i + 1);
  }

  return 0;
}
