// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file scaling.hpp
/// @brief Unsigned rational scaling and integer rounding.

#pragma once

#ifndef MICROUTIL_SCALING_HPP
#define MICROUTIL_SCALING_HPP

#include "alignment.hpp"
namespace microutil
{
/// @brief Divide unsigned counts, rounding nearest with ties upward.
/// @pre divisor is nonzero.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T round_div(T value, T divisor) noexcept
{
    const auto remainder = value % divisor;
    return static_cast<T>((value / divisor) + ((remainder >= (divisor - remainder)) ? 1U : 0U));
}
/// @brief Round an unsigned quotient to nearest with ties upward.
/// @pre divisor is nonzero.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T div_round_nearest(T value, T divisor) noexcept
{
    return round_div(value, divisor);
}
/// @brief Round down to a positive multiple.
/// @pre multiple is nonzero.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T round_down_multiple(T value, T multiple) noexcept
{
    return align_down(value, multiple);
}
/// @brief Round up to a positive multiple.
/// @pre multiple is nonzero and the result fits. Use checked_align_up for untrusted inputs.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T round_up_multiple(T value, T multiple) noexcept
{
    return static_cast<T>(value + alignment_padding(value, multiple));
}
/// @brief Compute the floor of the unsigned square root with no floating-point operations.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T integer_sqrt(T value) noexcept
{
    if (value < 2)
    {
        return value;
    }
    T low  = 1;
    T high = static_cast<T>((value / 2) + 1);
    while (low < high)
    {
        const auto mid = static_cast<T>(low + (((high - low) + 1) / 2));
        if (mid <= (value / mid))
        {
            low = mid;
        }
        else
        {
            high = static_cast<T>(mid - 1);
        }
    }
    return low;
}
/// @brief Direction for integral rational conversions. Nearest ties round away from zero.
enum class rounding_mode
{
    toward_zero,
    toward_negative_infinity,
    toward_positive_infinity,
    nearest
};
namespace detail
{
/// @brief Compute floor(a times b divided by divisor), even when the intermediate product overflows.
/// @return True on zero divisor or quotient overflow, leaving out unchanged.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool mul_div_parts(T a, T b, T divisor, T& out, T& residue) noexcept
{
    if (divisor == 0)
    {
        return true;
    }
    T product{};
    if (!checked_mul(a, b, product))
    {
        residue = static_cast<T>(product % divisor);
        out     = static_cast<T>(product / divisor);
        return false;
    }
    // Maintain quotient and remainder of a times the processed prefix of b.
    const T    whole = static_cast<T>(a / divisor);
    const T    part  = static_cast<T>(a % divisor);
    T          quotient{};
    T          remainder{};
    const auto accumulate = [&](T term)
    {
        const auto gap = divisor - term;
        if (remainder >= gap)
        {
            remainder = static_cast<T>(remainder - gap);
            return checked_add(quotient, T{1}, quotient);
        }
        remainder = static_cast<T>(remainder + term);
        return false;
    };
    for (int bit = std::numeric_limits<T>::digits - 1; bit >= 0; --bit)
    {
        if (checked_add(quotient, quotient, quotient) || accumulate(remainder))
        {
            return true;
        }
        if ((((b >> bit) & T{1}) != 0) && (checked_add(quotient, whole, quotient) || accumulate(part)))
        {
            return true;
        }
    }
    residue = remainder;
    out     = quotient;
    return false;
}
}  // namespace detail
/// @brief Multiply then divide with selectable rounding. Zero divisors and overflowing results preserve out and return
/// true.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool checked_mul_div(T a, T b, T divisor, T& out, rounding_mode mode) noexcept
{
    T value{};
    T residue{};
    if (detail::mul_div_parts(a, b, divisor, value, residue))
    {
        return true;
    }
    if (((mode == rounding_mode::toward_positive_infinity) && (residue != 0)) ||
        ((mode == rounding_mode::nearest) && (residue >= (divisor - residue))))
    {
        return checked_add(value, T{1}, out);
    }
    out = value;
    return false;
}
/// @brief Compute the floor quotient, preserving out on failure.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool checked_mul_div(T a, T b, T divisor, T& out) noexcept
{
    return checked_mul_div(a, b, divisor, out, rounding_mode::toward_zero);
}
/// @brief Compute a ceiling quotient without an overflowing intermediate.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool checked_mul_div_ceil(T a, T b, T divisor, T& out) noexcept
{
    return checked_mul_div(a, b, divisor, out, rounding_mode::toward_positive_infinity);
}
/// @brief Round a rational product to nearest, ties upward.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool checked_mul_div_nearest(T a, T b, T divisor, T& out) noexcept
{
    return checked_mul_div(a, b, divisor, out, rounding_mode::nearest);
}
/// @brief Saturate an excessive quotient or zero divisor to the largest value.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T mul_div(T a, T b, T divisor) noexcept
{
    T result{};
    return checked_mul_div(a, b, divisor, result) ? std::numeric_limits<T>::max() : result;
}
/// @brief Map an unsigned input between inclusive ranges with clamping and rounding toward the first output.
/// @pre in_low is less than in_high. Output endpoints may be reversed.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T scale_range(T value, T in_low, T in_high, T first, T last) noexcept
{
    if (value <= in_low)
    {
        return first;
    }
    if (value >= in_high)
    {
        return last;
    }
    const auto offset = mul_div(static_cast<T>(value - in_low), static_cast<T>(abs_diff(first, last)),
                                static_cast<T>(in_high - in_low));
    return (first <= last) ? static_cast<T>(first + offset) : static_cast<T>(first - offset);
}
}  // namespace microutil

#endif  // MICROUTIL_SCALING_HPP
