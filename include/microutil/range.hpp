// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file range.hpp
/// @brief Bounded buffer and address range predicates.

#pragma once

#ifndef MICROUTIL_RANGE_HPP
#define MICROUTIL_RANGE_HPP

#include "numeric.hpp"
namespace microutil
{
/// @brief Test containment in a buffer. An empty range may start at capacity.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool range_within(T offset, T length, T capacity) noexcept
{
    return (offset <= capacity) && (length <= (capacity - offset));
}
/// @brief Test nonempty linear ranges for overlap. Invalid or wrapping ranges return false.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool ranges_overlap(T first, T count, T other, T other_count) noexcept
{
    if (!range_fits(first, count) || !range_fits(other, other_count))
    {
        return false;
    }
    return (first <= other) ? ((other - first) < count) : ((first - other) < other_count);
}
}  // namespace microutil

#endif  // MICROUTIL_RANGE_HPP
