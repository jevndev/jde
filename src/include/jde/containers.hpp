#pragma once

#include <utility>

namespace jde
{

namespace detail
{

template <typename T1, typename T2>
static constexpr auto is_assignment_consteval_v = noexcept(std::declval<T1>() = std::declval<T2>());

}

template <typename T>
class reference_wrapper
{
public:
    explicit constexpr reference_wrapper(T& t) noexcept: m_reference{t} {};
    explicit constexpr reference_wrapper(T&& t) = delete;
    explicit constexpr reference_wrapper(const reference_wrapper& rhs) noexcept = default;
    explicit constexpr reference_wrapper(reference_wrapper&& rhs) noexcept = default;
    constexpr reference_wrapper& operator=(const reference_wrapper& rhs) noexcept(detail::is_assignment_consteval_v<T&, T&>) = default;
    constexpr reference_wrapper& operator=(reference_wrapper&& rhs) noexcept(detail::is_assignment_consteval_v<T&, T&>) = default;
    constexpr ~reference_wrapper() = default;

    constexpr reference_wrapper& operator=(const T& rhs) noexcept(detail::is_assignment_consteval_v<T&, const T&>)
    {
        m_reference = rhs;
        return *this;
    }

    [[nodiscard]] constexpr operator T&() { return m_reference; }
private:
    T& m_reference;
};

}
