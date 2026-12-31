// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file utility.hpp
/// @brief Enum conversion and forwarding helpers.

#pragma once

#ifndef MICROUTIL_UTILITY_HPP
#define MICROUTIL_UTILITY_HPP

#include "config.hpp"
#include <type_traits>
#include <utility>
namespace microutil
{

/// @brief Convert an enumeration to its underlying type.
/// @param e Enumerator.
/// @return Underlying integer value.
template<class E>
    requires std::is_enum_v<E>
[[nodiscard]] constexpr auto to_underlying(E e) noexcept
{
#if defined(__cpp_lib_to_underlying) && __cpp_lib_to_underlying >= 202102L
    return std::to_underlying(e);
#else
    return static_cast<std::underlying_type_t<E>>(e);
#endif
}

/// @brief Apply the const qualification and reference category of Like.
/// @param v Object to forward.
/// @tparam Like Type supplying the forwarding category.
/// @return Reference to v preserving its existing cv qualifications.
template<class Like, class T>
[[nodiscard]] constexpr decltype(auto) forward_like(T&& v) noexcept
{
#if defined(__cpp_lib_forward_like) && __cpp_lib_forward_like >= 202207L
    // Clang 18 with libstdc++ 14 advertises forward_like but can fail return type deduction.
    if constexpr (requires { std::forward_like<Like>(std::forward<T>(v)); })
    {
        return std::forward_like<Like>(std::forward<T>(v));
    }
    else
#endif
    {
        using B = std::remove_reference_t<T>;
        using Q = std::conditional_t<std::is_const_v<std::remove_reference_t<Like>>, std::add_const_t<B>, B>;
        if constexpr (std::is_lvalue_reference_v<Like&&>)
        {
            return static_cast<Q&>(v);
        }
        else
        {
            return static_cast<Q&&>(std::forward<T>(v));
        }
    }
}
}  // namespace microutil

#endif  // MICROUTIL_UTILITY_HPP
