// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file checked.hpp
/// @brief Overflow detection for integer arithmetic.

#pragma once

#ifndef MICROUTIL_CHECKED_HPP
#define MICROUTIL_CHECKED_HPP

#include <concepts>
#include <limits>
#include <type_traits>
namespace microutil
{
namespace detail
{
template<class T>
concept checked_int = std::integral<T> && !std::same_as<T, bool>;
}
// Return true on overflow, leaving output unchanged. Distinct from std::ckd_* API.

/// @brief Check the integer sum for overflow.
/// @param a Left operand.
/// @param b Right operand.
/// @param [out] out Result, unchanged on overflow.
/// @return True on overflow, false on success.
template<detail::checked_int T>
[[nodiscard]] constexpr bool checked_add(T a, T b, T& out) noexcept
{
    constexpr T hi = std::numeric_limits<T>::max();
    constexpr T lo = std::numeric_limits<T>::min();
    if constexpr (std::is_unsigned_v<T>)
    {
        if (b > (hi - a))
        {
            return true;
        }
    }
    else if (((b > 0) && (a > (hi - b))) || ((b < 0) && (a < (lo - b))))
    {
        return true;
    }
    out = static_cast<T>(a + b);
    return false;
}

/// @brief Check the integer difference for overflow.
/// @param a Left operand.
/// @param b Right operand.
/// @param [out] out Result, unchanged on overflow.
/// @return True on overflow, false on success.
template<detail::checked_int T>
[[nodiscard]] constexpr bool checked_sub(T a, T b, T& out) noexcept
{
    constexpr T hi = std::numeric_limits<T>::max();
    constexpr T lo = std::numeric_limits<T>::min();
    if constexpr (std::is_unsigned_v<T>)
    {
        if (a < b)
        {
            return true;
        }
    }
    else if (((b < 0) && (a > (hi + b))) || ((b > 0) && (a < (lo + b))))
    {
        return true;
    }
    out = static_cast<T>(a - b);
    return false;
}

/// @brief Check the integer product for overflow.
/// @param a Left operand.
/// @param b Right operand.
/// @param [out] out Result, unchanged on overflow.
/// @return True on overflow, false on success.
template<detail::checked_int T>
[[nodiscard]] constexpr bool checked_mul(T a, T b, T& out) noexcept
{
    constexpr T hi = std::numeric_limits<T>::max();
    constexpr T lo = std::numeric_limits<T>::min();
    if (!a || !b)
    {
        out = 0;
        return false;
    }
    if constexpr (std::is_unsigned_v<T>)
    {
        if (a > (hi / b))
        {
            return true;
        }
    }
    else
    {
        if (a > 0)
        {
            if ((b > 0) && (a > (hi / b)))
            {
                return true;
            }
            if ((b < 0) && (b < (lo / a)))
            {
                return true;
            }
        }
        else
        {
            if ((b > 0) && (a < (lo / b)))
            {
                return true;
            }
            if ((b < 0) && (a < (hi / b)))
            {
                return true;
            }
        }
    }
    out = static_cast<T>(a * b);
    return false;
}
/// @brief Divide toward zero. Return true on division by zero or overflow and preserve out.
template<detail::checked_int T>
[[nodiscard]] constexpr bool checked_div(T a, T b, T& out) noexcept
{
    if (b == 0)
    {
        return true;
    }
    if constexpr (std::is_signed_v<T>)
    {
        if ((a == std::numeric_limits<T>::min()) && (b == T{-1}))
        {
            return true;
        }
    }
    out = static_cast<T>(a / b);
    return false;
}
/// @brief Negate if representable. Return true on overflow and preserve out.
template<detail::checked_int T>
[[nodiscard]] constexpr bool checked_negate(T value, T& out) noexcept
{
    return checked_sub(T{0}, value, out);
}
/// @brief Compute a times b then add c. Either intermediate overflow preserves out and returns true.
template<detail::checked_int T>
[[nodiscard]] constexpr bool checked_mul_add(T a, T b, T c, T& out) noexcept
{
    T product{};
    return checked_mul(a, b, product) || checked_add(product, c, out);
}
}  // namespace microutil

#endif  // MICROUTIL_CHECKED_HPP
