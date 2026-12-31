// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file timing.hpp
/// @brief Clock-free tick and frequency conversions.

#pragma once

#ifndef MICROUTIL_TIMING_HPP
#define MICROUTIL_TIMING_HPP

#include "scaling.hpp"
#include <cstdint>
namespace microutil
{
namespace detail
{
/// @brief Convert a nonnegative rational quantity with saturation on failure.
[[nodiscard]] constexpr std::uint64_t ratio(std::uint64_t a, std::uint64_t b, std::uint64_t divisor,
                                            rounding_mode mode) noexcept
{
    std::uint64_t out{};
    return checked_mul_div(a, b, divisor, out, mode) ? std::numeric_limits<std::uint64_t>::max() : out;
}
}  // namespace detail
/// @brief Convert ticks to milliseconds, truncating by default.
[[nodiscard]] constexpr std::uint64_t ticks_to_ms(std::uint64_t ticks, std::uint64_t hz,
                                                  rounding_mode mode = rounding_mode::toward_zero) noexcept
{
    return detail::ratio(ticks, 1'000, hz, mode);
}
/// @brief Convert milliseconds to timeout ticks, rounding upward by default.
/// @details Both millisecond conversions return UINT64_MAX on zero frequency or overflow.
[[nodiscard]] constexpr std::uint64_t ms_to_ticks(std::uint64_t duration, std::uint64_t hz,
                                                  rounding_mode mode = rounding_mode::toward_positive_infinity) noexcept
{
    return (hz == 0) ? std::numeric_limits<std::uint64_t>::max() : detail::ratio(duration, hz, 1'000, mode);
}
/// @brief Convert ticks to microseconds, truncating by default. Zero frequency saturates.
[[nodiscard]] constexpr std::uint64_t ticks_to_us(std::uint64_t ticks, std::uint64_t hz,
                                                  rounding_mode mode = rounding_mode::toward_zero) noexcept
{
    return detail::ratio(ticks, 1'000'000, hz, mode);
}
/// @brief Convert microseconds to timeout ticks, rounding upward by default. Zero frequency saturates.
[[nodiscard]] constexpr std::uint64_t us_to_ticks(std::uint64_t duration, std::uint64_t hz,
                                                  rounding_mode mode = rounding_mode::toward_positive_infinity) noexcept
{
    return (hz == 0) ? std::numeric_limits<std::uint64_t>::max() : detail::ratio(duration, hz, 1'000'000, mode);
}
/// @brief Convert ticks to nanoseconds, truncating by default. Zero frequency saturates.
[[nodiscard]] constexpr std::uint64_t ticks_to_ns(std::uint64_t ticks, std::uint64_t hz,
                                                  rounding_mode mode = rounding_mode::toward_zero) noexcept
{
    return detail::ratio(ticks, 1'000'000'000, hz, mode);
}
/// @brief Convert nanoseconds to timeout ticks, rounding upward by default. Zero frequency saturates.
[[nodiscard]] constexpr std::uint64_t ns_to_ticks(std::uint64_t duration, std::uint64_t hz,
                                                  rounding_mode mode = rounding_mode::toward_positive_infinity) noexcept
{
    return (hz == 0) ? std::numeric_limits<std::uint64_t>::max() : detail::ratio(duration, hz, 1'000'000'000, mode);
}
/// @brief Convert hertz to a period in nanoseconds by default. Zero frequency saturates.
[[nodiscard]] constexpr std::uint64_t frequency_to_period(std::uint64_t hz,
                                                          std::uint64_t units_per_second = 1'000'000'000,
                                                          rounding_mode mode = rounding_mode::nearest) noexcept
{
    return detail::ratio(units_per_second, 1, hz, mode);
}
/// @brief Convert a period in the specified units to hertz. Zero period saturates.
[[nodiscard]] constexpr std::uint64_t period_to_frequency(std::uint64_t period,
                                                          std::uint64_t units_per_second = 1'000'000'000,
                                                          rounding_mode mode = rounding_mode::nearest) noexcept
{
    return detail::ratio(units_per_second, 1, period, mode);
}
/// @brief Signed error relative to the target, rounded to nearest ppm. A zero target returns INT64_MAX.
[[nodiscard]] constexpr std::int64_t frequency_error_ppm(std::uint64_t actual, std::uint64_t target) noexcept
{
    const auto     magnitude = detail::ratio(abs_diff(actual, target), 1'000'000, target, rounding_mode::nearest);
    constexpr auto limit     = std::numeric_limits<std::int64_t>::max();
    if (magnitude > static_cast<std::uint64_t>(limit))
    {
        return limit;
    }
    const auto ppm = static_cast<std::int64_t>(magnitude);
    return (actual < target) ? -ppm : ppm;
}
}  // namespace microutil

#endif  // MICROUTIL_TIMING_HPP
