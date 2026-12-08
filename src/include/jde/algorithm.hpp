#pragma once

#include <algorithm>
#include <concepts>
#include <optional>
#include <ranges>

#include "jde/containers.hpp"   // IWYU pragma: keep (clang can complain if no longer using jde::reference_wrapper)

namespace jde
{
namespace detail {
template <typename R>
concept stable_ref_range =
    std::ranges::forward_range<R>
    && std::ranges::borrowed_range<R>
    && std::is_lvalue_reference_v<std::ranges::range_reference_t<R>>;

template <typename T>
using optional_ref =
#if __cpp_lib_optional >= 202506L
    std::optional<T&>;
#else
    std::optional<jde::reference_wrapper<T>>;
#endif

template <typename R>
using find_result_t = std::conditional_t<
    stable_ref_range<R>,
    optional_ref<std::remove_reference_t<std::ranges::range_reference_t<R>>>,
    std::optional<std::ranges::range_value_t<R>>>;

}

template <std::ranges::input_range R, typename Pred>
    requires (!std::is_rvalue_reference_v<std::ranges::range_reference_t<R>>)
          && (detail::stable_ref_range<R>
              || std::constructible_from<std::ranges::range_value_t<R>,
                                         std::ranges::range_reference_t<R>>)
[[nodiscard]] constexpr detail::find_result_t<R> find_if(R&& r, Pred&& pred)
{
    const auto it = std::ranges::find_if(r, std::ref(pred));

    if (it == std::ranges::end(r)) { return std::nullopt; }
    return detail::find_result_t<R>(std::in_place, *it);
}

template <std::ranges::input_range R, typename T>
    requires std::equality_comparable_with<std::ranges::range_value_t<R>, T>
[[nodiscard]] constexpr auto find(R&& r, const T& v)
{
    return find_if(std::forward<R>(r), std::move([&v](const auto& e){ return e == v;}));
}

}
