// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file integer.hpp
/// @brief Signed scaling and integer bit counts.

#pragma once

#ifndef MICROUTIL_INTEGER_HPP
#define MICROUTIL_INTEGER_HPP

#include "bit.hpp"
#include "scaling.hpp"
#include <numeric>
namespace microutil
{
using std::midpoint;
/// @brief Binary digits required to represent an unsigned value. Zero requires zero bits.
template<detail::uint T>
[[nodiscard]] constexpr unsigned bits_required(T value) noexcept
{
    return static_cast<unsigned>(std::bit_width(value));
}
/// @brief Minimum whole storage bytes for the significant bits.
template<detail::uint T>
[[nodiscard]] constexpr unsigned bytes_required(T value) noexcept
{
    return ceil_div(bits_required(value), static_cast<unsigned>(CHAR_BIT));
}
/// @brief Address bits for count distinct states. Zero and one both require zero.
template<detail::uint T>
[[nodiscard]] constexpr unsigned bits_for_count(T count) noexcept
{
    return (count == 0) ? 0U : bits_required(static_cast<T>(count - 1));
}
/// @brief Base-two logarithm rounded down. Zero returns zero.
template<detail::uint T>
[[nodiscard]] constexpr unsigned integer_log2_floor(T value) noexcept
{
    return (value == 0) ? 0U : (bits_required(value) - 1U);
}
/// @brief Base-two logarithm rounded up. Zero returns zero.
template<detail::uint T>
[[nodiscard]] constexpr unsigned integer_log2_ceil(T value) noexcept
{
    return bits_for_count(value);
}
/// @brief Round to nearest multiple, ties upward. Zero multiple or overflow saturates.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T round_to_multiple(T value, T multiple) noexcept
{
    T out{};
    if ((multiple == 0) || checked_mul(round_div(value, multiple), multiple, out))
    {
        return std::numeric_limits<T>::max();
    }
    return out;
}
/// @brief Absolute value clamped at the positive maximum.
template<std::signed_integral T>
[[nodiscard]] constexpr T saturating_abs(T value) noexcept
{
    if (value == std::numeric_limits<T>::min())
    {
        return std::numeric_limits<T>::max();
    }
    return (value < 0) ? static_cast<T>(-value) : value;
}
/// @brief Signed product quotient. Clamp overflow to the signed endpoints, with zero divisor returning the maximum.
template<std::signed_integral T>
[[nodiscard]] constexpr T mul_div_signed(T a, T b, T divisor, rounding_mode mode = rounding_mode::toward_zero) noexcept
{
    constexpr T hi = std::numeric_limits<T>::max();
    constexpr T lo = std::numeric_limits<T>::min();
    if (divisor == 0)
    {
        return hi;
    }
    const bool negative = ((a < 0) != (b < 0)) != (divisor < 0);
    if (negative)
    {
        if (mode == rounding_mode::toward_positive_infinity)
        {
            mode = rounding_mode::toward_zero;
        }
        else if (mode == rounding_mode::toward_negative_infinity)
        {
            mode = rounding_mode::toward_positive_infinity;
        }
    }
    std::make_unsigned_t<T> magnitude{};
    if (checked_mul_div(unsigned_abs(a), unsigned_abs(b), unsigned_abs(divisor), magnitude, mode) ||
        (magnitude > static_cast<std::make_unsigned_t<T>>(hi)))
    {
        return negative ? lo : hi;
    }
    const auto value = static_cast<T>(magnitude);
    return negative ? static_cast<T>(-value) : value;
}
/// @brief Clamp and map an increasing signed input interval to either output direction, rounding toward first.
/// @pre low is less than high.
template<std::signed_integral T>
[[nodiscard]] constexpr T scale_range_signed(T value, T low, T high, T first, T last) noexcept
{
    if (value <= low)
    {
        return first;
    }
    if (value >= high)
    {
        return last;
    }
    using U       = std::make_unsigned_t<T>;
    const U delta = mul_div(abs_diff(value, low), abs_diff(first, last), abs_diff(high, low));
    const U base  = static_cast<U>(first);
    return (first <= last) ? static_cast<T>(static_cast<U>(base + delta))
                           : static_cast<T>(static_cast<U>(base - delta));
}
}  // namespace microutil

#endif  // MICROUTIL_INTEGER_HPP
