// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file boundary.hpp
/// @brief Checked linear memory and page calculations.

#pragma once

#ifndef MICROUTIL_BOUNDARY_HPP
#define MICROUTIL_BOUNDARY_HPP

#include "alignment.hpp"
#include "range.hpp"
#include "bit.hpp"
namespace microutil
{
/// @brief Classify a pair of linear ranges without conflating invalid bounds and disjointness.
enum class range_relation
{
    invalid,
    disjoint,
    overlapping
};
/// @brief Reject empty or wrapping ranges before testing intersection.
template<detail::unsigned_count T>
[[nodiscard]] constexpr range_relation classify_ranges(T first, T count, T other, T length) noexcept
{
    if (!range_fits(first, count) || !range_fits(other, length))
    {
        return range_relation::invalid;
    }
    return ranges_overlap(first, count, other, length) ? range_relation::overlapping : range_relation::disjoint;
}
/// @brief Check containment of two valid nonempty address ranges.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool range_contains(T first, T count, T other, T length) noexcept
{
    return range_fits(first, count) && (other >= first) && (length != 0) &&
           range_within(static_cast<T>(other - first), length, count);
}
/// @brief Require alignment to be a positive power of two and value to satisfy it.
template<detail::uint T>
[[nodiscard]] constexpr bool is_power_of_two_aligned(T value, T alignment) noexcept
{
    return std::has_single_bit(alignment) && is_aligned(value, alignment);
}
/// @brief Page containing address. Page size must be positive.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T page_index(T address, T size) noexcept
{
    return static_cast<T>(address / size);
}
/// @brief Offset into a page of positive size.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T page_offset(T address, T size) noexcept
{
    return static_cast<T>(address % size);
}
/// @brief Pages for a byte count starting at a page boundary. Size must be positive.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T pages_required(T length, T size) noexcept
{
    return ceil_div(length, size);
}
/// @brief Space up to the next strictly greater boundary. Size must be positive.
template<detail::unsigned_count T>
[[nodiscard]] constexpr T bytes_until_boundary(T address, T size) noexcept
{
    return static_cast<T>(size - page_offset(address, size));
}
/// @brief True when a transfer extends beyond the current page. Size must be positive.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool crosses_boundary(T address, T length, T size) noexcept
{
    return length > bytes_until_boundary(address, size);
}
/// @brief Expand a nonempty range to whole blocks. Reject invalid ranges, zero size, aliased outputs and overflow.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool checked_align_range(T address, T length, T size, T& start, T& bytes) noexcept
{
    if ((size == 0) || !range_fits(address, length) || (&start == &bytes))
    {
        return true;
    }
    const T base = align_down(address, size);
    T       span{};
    if (checked_add(static_cast<T>(address - base), length, span) || checked_align_up(span, size, span) ||
        !range_fits(base, span))
    {
        return true;
    }
    start = base;
    bytes = span;
    return false;
}
/// @brief Compute cache maintenance bounds for power-of-two line sizes, returning true on failure.
template<detail::uint T>
[[nodiscard]] constexpr bool cache_line_range(T address, T length, T size, T& start, T& bytes) noexcept
{
    return !std::has_single_bit(size) || checked_align_range(address, length, size, start, bytes);
}
}  // namespace microutil

#endif  // MICROUTIL_BOUNDARY_HPP
