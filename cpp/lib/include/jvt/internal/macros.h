#pragma once
#include <stdexcept>

#define CHECK(cnd, msg)                                                        \
  do {                                                                         \
    if (!(cnd))                                                                \
      throw std::runtime_error(msg);                                           \
  } while (0)
