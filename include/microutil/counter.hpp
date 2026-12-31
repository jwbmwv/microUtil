// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file counter.hpp
/// @brief Wrapping tick comparisons and ring indices.

#pragma once

#ifndef MICROUTIL_COUNTER_HPP
#define MICROUTIL_COUNTER_HPP

#include "numeric.hpp"
#include <cstddef>
namespace microutil
{
/// @brief Return the unsigned modular tick difference. Actual elapsed time must be less than a full period.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T elapsed(T now, T start) noexcept
{
    return static_cast<T>(now - start);
}
/// @brief Check an interval before a full counter period has elapsed.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool has_elapsed(T now, T start, T interval) noexcept
{
    return elapsed(now, start) >= interval;
}
/// @brief Test whether a follows b by less than half a period. Equal and antipodal counts return false.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool counter_after(T a, T b) noexcept
{
    const T delta = elapsed(a, b);
    return (delta != 0) && (delta <= (std::numeric_limits<T>::max() / 2));
}
/// @brief Test whether a precedes b by less than half a period.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool counter_before(T a, T b) noexcept
{
    return counter_after(b, a);
}
/// @brief Advance in a ring with fixed nonzero capacity.
/// @pre index is below Capacity.
template<std::size_t Capacity>
    requires(Capacity > 0)
[[nodiscard]] constexpr std::size_t next_index(std::size_t index) noexcept
{
    return next_index(index, Capacity);
}
/// @brief Step backward, wrapping from zero to the last slot.
/// @pre index is below capacity.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T previous_index(T index, T capacity) noexcept
{
    return (index == 0) ? static_cast<T>(capacity - 1) : static_cast<T>(index - 1);
}
/// @brief Advance by any unsigned distance without overflowing the index.
/// @pre index is below capacity.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T advance_index(T index, T amount, T capacity) noexcept
{
    const auto step = (amount < capacity) ? amount : (amount % capacity);
    const auto room = capacity - index;
    return (step >= room) ? static_cast<T>(step - room) : static_cast<T>(index + step);
}
/// @brief Return the forward distance between two ring positions.
/// @pre Both positions are below capacity.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T circular_distance(T from, T to, T capacity) noexcept
{
    return (to >= from) ? static_cast<T>(to - from) : static_cast<T>(capacity - (from - to));
}
/// @brief Difference modulo 2^Bits for a narrow hardware counter in a wider register.
template<unsigned Bits, detail::unsigned_count T>
    requires(Bits > 0 && Bits <= std::numeric_limits<T>::digits)
[[nodiscard]] constexpr T elapsed_bits(T now, T start) noexcept
{
    constexpr auto mask = static_cast<T>(std::numeric_limits<T>::max() >> (std::numeric_limits<T>::digits - Bits));
    return static_cast<T>(elapsed(now, start) & mask);
}
/// @brief Test a timeout within one period of a narrow hardware counter.
template<unsigned Bits, detail::unsigned_count T>
    requires(Bits > 0 && Bits <= std::numeric_limits<T>::digits)
[[nodiscard]] constexpr bool has_elapsed_bits(T now, T start, T interval) noexcept
{
    return elapsed_bits<Bits>(now, start) >= interval;
}
/// @brief Forward distance on a programmable timer. Both samples must be below period.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T elapsed_modulo(T now, T start, T period) noexcept
{
    return circular_distance(start, now, period);
}
/// @brief Down-counter distance modulo its full storage width.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T elapsed_down(T now, T start) noexcept
{
    return static_cast<T>(start - now);
}
/// @brief Down-counter distance. Both samples must be below period.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T elapsed_down(T now, T start, T period) noexcept
{
    return circular_distance(now, start, period);
}
/// @brief Signed modular displacement. True separation must be strictly below half the period.
template<detail::unsigned_count T>
[[nodiscard]] constexpr auto counter_delta(T now, T start) noexcept
{
    return static_cast<std::make_signed_t<T>>(elapsed(now, start));
}
/// @brief Extend a sample using the previous extended value. Sample at least once per period, strictly before a full
/// lap.
template<unsigned Bits, detail::unsigned_count Wide, detail::unsigned_count T>
    requires(Bits > 0 && Bits <= std::numeric_limits<T>::digits && Bits <= std::numeric_limits<Wide>::digits)
[[nodiscard]] constexpr Wide extend_counter(Wide previous, T sample) noexcept
{
    return static_cast<Wide>(previous + elapsed_bits<Bits>(static_cast<Wide>(sample), previous));
}
}  // namespace microutil

#endif  // MICROUTIL_COUNTER_HPP
