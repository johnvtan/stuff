#pragma once

#include <cstddef>
#include <stdexcept>

namespace jvt::test {

// Test class to throw on Nth move constructor
struct ThrowOn {

  struct Cfg {
    bool move_construct = false;
    bool move_assign_before = false;
    bool move_assign_after = false;
    bool copy_construct = false;
    bool copy_assign = false;
    bool constructor = false;
  };

  ThrowOn() = default;

  // not explicit, this can implicitly convert, it's fine
  ThrowOn(Cfg cfg) : cfg_(cfg) {
    if (cfg_.constructor) {
      throw std::runtime_error("throw on constructor");
    }
  }

  ThrowOn(ThrowOn &&other) : cfg_(other.cfg_) {
    other.cfg_ = {};
    if (cfg_.move_construct) {
      throw std::runtime_error("throw on move construct!");
    }
  }

  ThrowOn &operator=(ThrowOn &&other) {
    if (other.cfg_.move_assign_before) {
      throw std::runtime_error("throw on move assign before modify");
    }
    cfg_ = other.cfg_;
    other.cfg_ = {};

    if (other.cfg_.move_assign_after) {
      throw std::runtime_error("throw on move assign after modify");
    }

    return *this;
  }

  ThrowOn(const ThrowOn &other) : cfg_(other.cfg_) {
    if (cfg_.copy_construct) {
      throw std::runtime_error("throw on copy construct!");
    }
  }

  ThrowOn &operator=(const ThrowOn &other) {
    if (other.cfg_.copy_assign) {
      throw std::runtime_error("throw on copy assign");
    }
    cfg_ = other.cfg_;
    return *this;
  }

private:
  Cfg cfg_;
};

} // namespace jvt::test
