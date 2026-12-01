#pragma once

#define EXPECT_RUNTIME_ERROR(expr)                                             \
  do {                                                                         \
    bool caught = false;                                                       \
    try {                                                                      \
      expr;                                                                    \
    } catch (const std::runtime_error &) {                                     \
      caught = true;                                                           \
    }                                                                          \
    assert(caught && "expected runtime error for " #expr);                     \
  } while (0);
