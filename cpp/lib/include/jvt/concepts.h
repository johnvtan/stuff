#pragma once

#include <concepts>

namespace jvt {

template <typename Fn>
concept NullaryFn =
    std::invocable<Fn> && std::same_as<std::invoke_result_t<Fn>, void>;

} // namespace jvt
