// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file saturation.hpp
/// @brief Saturating integer arithmetic.

#pragma once

#ifndef MICROUTIL_SATURATION_HPP
#define MICROUTIL_SATURATION_HPP

#include "config.hpp"
#include <concepts>
#include <limits>
#include <numeric>
#include <type_traits>
namespace microutil
{
namespace detail
{
template<class T>
concept sat_int = std::integral<T> && !std::same_as<T, bool> && !std::same_as<T, char> && !std::same_as<T, wchar_t> &&
                  !std::same_as<T, char8_t> && !std::same_as<T, char16_t> && !std::same_as<T, char32_t>;
}

/// @brief Compute a saturating integer sum.
/// @param a Left operand.
/// @param b Right operand.
/// @return The mathematical sum truncated toward zero and clamped to the result type.
template<detail::sat_int T>
[[nodiscard]] constexpr T add_sat(T a, T b) noexcept
{
#if MICROUTIL_STD_SAT
    return std::add_sat(a, b);
#else
    constexpr T hi = std::numeric_limits<T>::max();
    constexpr T lo = std::numeric_limits<T>::min();
    if constexpr (std::is_unsigned_v<T>)
    {
        return (b > (hi - a)) ? hi : static_cast<T>(a + b);
    }
    else
    {
        if ((b > 0) && (a > (hi - b)))
        {
            return hi;
        }
        if ((b < 0) && (a < (lo - b)))
        {
            return lo;
        }
        return static_cast<T>(a + b);
    }
#endif
}

/// @brief Compute a saturating integer difference.
/// @param a Left operand.
/// @param b Right operand.
/// @return The mathematical difference truncated toward zero and clamped to the result type.
template<detail::sat_int T>
[[nodiscard]] constexpr T sub_sat(T a, T b) noexcept
{
#if MICROUTIL_STD_SAT
    return std::sub_sat(a, b);
#else
    constexpr T hi = std::numeric_limits<T>::max();
    constexpr T lo = std::numeric_limits<T>::min();
    if constexpr (std::is_unsigned_v<T>)
    {
        return (a < b) ? T{0} : static_cast<T>(a - b);
    }
    else
    {
        if ((b < 0) && (a > (hi + b)))
        {
            return hi;
        }
        if ((b > 0) && (a < (lo + b)))
        {
            return lo;
        }
        return static_cast<T>(a - b);
    }
#endif
}

/// @brief Compute a saturating integer product.
/// @param a Left operand.
/// @param b Right operand.
/// @return The mathematical product truncated toward zero and clamped to the result type.
template<detail::sat_int T>
[[nodiscard]] constexpr T mul_sat(T a, T b) noexcept
{
#if MICROUTIL_STD_SAT
    return std::mul_sat(a, b);
#else
    constexpr T hi = std::numeric_limits<T>::max();
    constexpr T lo = std::numeric_limits<T>::min();
    if (!a || !b)
    {
        return 0;
    }
    if constexpr (std::is_unsigned_v<T>)
    {
        return (a > (hi / b)) ? hi : static_cast<T>(a * b);
    }
    else
    {
        if (a > 0)
        {
            if ((b > 0) && (a > (hi / b)))
            {
                return hi;
            }
            if ((b < 0) && (b < (lo / a)))
            {
                return lo;
            }
        }
        else
        {
            if ((b > 0) && (a < (lo / b)))
            {
                return lo;
            }
            if ((b < 0) && (a < (hi / b)))
            {
                return hi;
            }
        }
        return static_cast<T>(a * b);
    }
#endif
}

/// @brief Compute a saturating integer quotient.
/// @param a Left operand.
/// @param b Right operand.
/// @pre b is nonzero.
/// @return The mathematical quotient truncated toward zero and clamped to the result type.
template<detail::sat_int T>
[[nodiscard]] constexpr T div_sat(T a, T b) noexcept
{
#if MICROUTIL_STD_SAT
    return std::div_sat(a, b);
#else
    // Precondition b!=0
    if constexpr (std::is_signed_v<T>)
    {
        if ((a == std::numeric_limits<T>::min()) && (b == T{-1}))
        {
            return std::numeric_limits<T>::max();
        }
    }
    return static_cast<T>(a / b);
#endif
}
}  // namespace microutil

#endif  // MICROUTIL_SATURATION_HPP
