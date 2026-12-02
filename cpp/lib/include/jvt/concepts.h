#pragma once

#include <concepts>
#include <iterator>

namespace jvt {

// Concept for a 0-argument function that returns void.
template <typename Fn>
concept NullaryFn =
    std::invocable<Fn> && std::same_as<std::invoke_result_t<Fn>, void>;

// Concept for a hashable type.
template <typename T>
concept Hashable = requires(T a) { std::hash<T>{}(a); };

template <typename It, typename T>
concept InputIteratorOf =
    std::input_iterator<It> && std::same_as<std::iter_value_t<It>, T>;

} // namespace jvt
