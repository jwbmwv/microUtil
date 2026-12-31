// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file type_utils.hpp
/// @brief Compile-time type and enum queries.

#pragma once

#ifndef MICROUTIL_TYPE_UTILS_HPP
#define MICROUTIL_TYPE_UTILS_HPP

#include "utility.hpp"
#include <concepts>
#include <limits>
namespace microutil
{
/// @brief Number of value bits, excluding any sign bit.
template<std::integral T>
inline constexpr int type_bit_width = std::numeric_limits<T>::digits;
/// @brief Whether sizeof is valid at the point of instantiation.
template<class T>
concept complete_type = requires { sizeof(T); };
/// @brief Type trait form of complete_type.
template<class T>
using is_complete_type = std::bool_constant<complete_type<T>>;
/// @brief Dependent false for compile-time diagnostics.
template<class...>
inline constexpr bool dependent_false_v = false;
/// @brief Test an enum against a contiguous inclusive interval. Holes are not checked.
template<class E>
    requires std::is_enum_v<E>
[[nodiscard]] constexpr bool enum_in_range(E value, E low, E high) noexcept
{
    const auto v = microutil::to_underlying(value);
    return (v >= microutil::to_underlying(low)) && (v <= microutil::to_underlying(high));
}
}  // namespace microutil

#endif  // MICROUTIL_TYPE_UTILS_HPP
