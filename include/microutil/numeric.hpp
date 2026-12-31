// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file numeric.hpp
/// @brief Scalar, count and index operations.

#pragma once

#ifndef MICROUTIL_NUMERIC_HPP
#define MICROUTIL_NUMERIC_HPP

#include <concepts>
#include <limits>

namespace microutil
{
namespace detail
{
template<class T>
concept unsigned_count = std::unsigned_integral<T> && !std::same_as<T, bool>;
}

/// @brief Divide unsigned counts, rounding the quotient upward without overflowing.
/// @param value Total number of items.
/// @param divisor Number of items per group.
/// @pre divisor is nonzero.
/// @return Number of groups needed, including a partial final group.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T ceil_div(T value, T divisor) noexcept
{
    return static_cast<T>((value / divisor) + (((value % divisor) != 0) ? 1U : 0U));
}

/// @brief Advance an index in a circular sequence of arbitrary capacity.
/// @param index Current zero-based position.
/// @param capacity Number of positions.
/// @pre index is less than capacity.
/// @return The next position, wrapping the last position to zero.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T next_index(T index, T capacity) noexcept
{
    return (index == (capacity - 1)) ? T{0} : static_cast<T>(index + 1);
}

/// @brief Check whether every index in a nonempty span fits in the index type.
/// @param first First index, inclusive.
/// @param count Number of consecutive indices.
/// @return True if count is positive and the last index is representable.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool range_fits(T first, T count) noexcept
{
    return (count != 0) && ((count - 1) <= (std::numeric_limits<T>::max() - first));
}

/// @brief Determine the sign of a scalar without negating it.
/// @param value Arithmetic value to classify.
/// @return Minus one for negative, one for positive, zero for zero or unordered.
template<class T>
    requires((std::integral<T> && !std::same_as<T, bool>) || std::floating_point<T>)
[[nodiscard]] constexpr T sign(T value) noexcept
{
    return static_cast<T>((T{0} < value) - (value < T{0}));
}
/// @brief Return the unsigned magnitude, including for the signed minimum.
template<std::integral T>
    requires(!std::same_as<T, bool>)
[[nodiscard]] constexpr auto unsigned_abs(T value) noexcept
{
    using U = std::make_unsigned_t<T>;
    if constexpr (std::is_signed_v<T>)
    {
        if (value < 0)
        {
            return static_cast<U>(U{0} - static_cast<U>(value));
        }
    }
    return static_cast<U>(value);
}
/// @brief Return the unsigned distance between two integers without signed overflow.
template<std::integral T>
    requires(!std::same_as<T, bool>)
[[nodiscard]] constexpr auto abs_diff(T a, T b) noexcept
{
    using U      = std::make_unsigned_t<T>;
    const auto x = static_cast<U>(a);
    const auto y = static_cast<U>(b);
    return (a < b) ? static_cast<U>(y - x) : static_cast<U>(x - y);
}
}  // namespace microutil

#endif  // MICROUTIL_NUMERIC_HPP
