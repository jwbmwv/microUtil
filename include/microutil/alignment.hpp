// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file alignment.hpp
/// @brief Integer alignment and checked storage sizing.

#pragma once

#ifndef MICROUTIL_ALIGNMENT_HPP
#define MICROUTIL_ALIGNMENT_HPP

#include "numeric.hpp"
#include "checked.hpp"
#include <cstddef>

namespace microutil
{
/// @brief Test alignment to a positive multiple. Zero alignment is invalid.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool is_aligned(T value, T alignment) noexcept
{
    return (alignment != 0) && ((value % alignment) == 0);
}
/// @brief Round down to a multiple of alignment.
/// @pre alignment is nonzero.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T align_down(T value, T alignment) noexcept
{
    return static_cast<T>(value - (value % alignment));
}
/// @brief Compute the distance to the next aligned position, zero if already aligned.
/// @pre alignment is nonzero.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T alignment_padding(T value, T alignment) noexcept
{
    const auto remainder = value % alignment;
    return (remainder == 0) ? T{0} : static_cast<T>(alignment - remainder);
}
/// @brief Round up. Return true on zero alignment or overflow without modifying out.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool checked_align_up(T value, T alignment, T& out) noexcept
{
    return (alignment == 0) || checked_add(value, alignment_padding(value, alignment), out);
}
/// @brief Compute storage for count objects of T. Return true on overflow without modifying out.
template<class T, std::integral Count>
    requires(!std::same_as<Count, bool>)
[[nodiscard]] constexpr bool checked_size_bytes(Count count, std::size_t& out) noexcept
{
    if constexpr (std::is_signed_v<Count>)
    {
        if (count < 0)
        {
            return true;
        }
    }
    if constexpr (std::numeric_limits<Count>::digits > std::numeric_limits<std::size_t>::digits)
    {
        if (count > static_cast<Count>(std::numeric_limits<std::size_t>::max()))
        {
            return true;
        }
    }
    return checked_mul(static_cast<std::size_t>(count), sizeof(T), out);
}
}  // namespace microutil

#endif  // MICROUTIL_ALIGNMENT_HPP
