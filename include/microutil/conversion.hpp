// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file conversion.hpp
/// @brief Checked and saturating integer conversions.

#pragma once

#ifndef MICROUTIL_CONVERSION_HPP
#define MICROUTIL_CONVERSION_HPP

#include "saturation.hpp"
#include <utility>
namespace microutil
{
/// @brief Convert a standard integer, preserving out and returning true if unrepresentable.
template<detail::sat_int To, detail::sat_int From>
[[nodiscard]] constexpr bool checked_cast(From value, To& out) noexcept
{
    if (!std::in_range<To>(value))
    {
        return true;
    }
    // Preserve negative signed character values after the range check.
    // NOLINTNEXTLINE(bugprone-signed-char-misuse,cert-str34-c)
    out = static_cast<To>(value);
    return false;
}
/// @brief Clamp a standard integer to the destination range before conversion.
template<detail::sat_int To, detail::sat_int From>
[[nodiscard]] constexpr To saturate_cast(From value) noexcept
{
#if MICROUTIL_STD_SAT
    return std::saturate_cast<To>(value);
#else
    To result{};
    if (!checked_cast(value, result))
    {
        return result;
    }
    if constexpr (std::is_signed_v<From>)
    {
        if (value < 0)
        {
            return std::numeric_limits<To>::min();
        }
    }
    return std::numeric_limits<To>::max();
#endif
}
}  // namespace microutil

#endif  // MICROUTIL_CONVERSION_HPP
