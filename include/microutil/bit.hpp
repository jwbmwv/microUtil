// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file bit.hpp
/// @brief Bit permutations, byte reversal and unsigned shifts.

#pragma once

#ifndef MICROUTIL_BIT_HPP
#define MICROUTIL_BIT_HPP

#include "config.hpp"
#include <bit>
#include <climits>
#include <concepts>
#include <limits>
#include <type_traits>
namespace microutil
{
namespace detail
{
template<class T>
concept uint = std::same_as<T, unsigned char> || std::same_as<T, unsigned short> || std::same_as<T, unsigned int> ||
               std::same_as<T, unsigned long> || std::same_as<T, unsigned long long>;
}

/// @brief Reverse the order of bytes.
/// @param x Integral value.
/// @return Value with bytes in reverse order. The fallback requires eight-bit bytes and unique object representations.
template<std::integral T>
    requires(!std::same_as<T, bool>)
[[nodiscard]] constexpr T byteswap(T x) noexcept
{
#if defined(__cpp_lib_byteswap) && __cpp_lib_byteswap >= 202110L
    return std::byteswap(x);
#else
    static_assert((CHAR_BIT == 8) && std::has_unique_object_representations_v<T>);
    using U = std::make_unsigned_t<T>;
    U a     = std::bit_cast<U>(x);
    U b     = 0;
    for (unsigned i = 0; i < sizeof(T); ++i)
    {
        b = static_cast<U>((b << 8) | (a & U{255}));
        a = static_cast<U>(a >> 8);
    }
    return std::bit_cast<T>(b);
#endif
}

/// @brief Reverse all value bits.
/// @param x Unsigned input.
/// @return Input with the most significant and least significant bits exchanged, and so on.
template<detail::uint T>
[[nodiscard]] constexpr T bit_reverse(T x) noexcept
{
#if MICROUTIL_STD_BIT_PERM
    return std::bit_reverse(x);
#else
    T r = 0;
    for (int i = 0; i < std::numeric_limits<T>::digits; ++i)
    {
        r = static_cast<T>((r << 1) | (x & T{1}));
        x = static_cast<T>(x >> 1);
    }
    return r;
#endif
}

/// @brief Pack selected bits into the low positions.
/// @param x Unsigned input.
/// @param m Selection mask.
/// @return Selected bits in increasing position order, with remaining bits zero.
template<detail::uint T>
[[nodiscard]] constexpr T bit_compress(T x, T m) noexcept
{
#if MICROUTIL_STD_BIT_PERM
    return std::bit_compress(x, m);
#else
    T        r = 0;
    unsigned j = 0;
    for (unsigned i = 0; i < std::numeric_limits<T>::digits; ++i)
    {
        if ((m >> i) & T{1})
        {
            if ((x >> i) & T{1})
            {
                r = static_cast<T>(r | (T{1} << j));
            }
            ++j;
        }
    }
    return r;
#endif
}

/// @brief Deposit low bits into selected positions.
/// @param x Packed bits.
/// @param m Destination mask.
/// @return Bits scattered in increasing position order, with unselected bits zero.
template<detail::uint T>
[[nodiscard]] constexpr T bit_expand(T x, T m) noexcept
{
#if MICROUTIL_STD_BIT_PERM
    return std::bit_expand(x, m);
#else
    T        r = 0;
    unsigned j = 0;
    for (unsigned i = 0; i < std::numeric_limits<T>::digits; ++i)
    {
        if ((m >> i) & T{1})
        {
            if ((x >> j) & T{1})
            {
                r = static_cast<T>(r | (T{1} << i));
            }
            ++j;
        }
    }
    return r;
#endif
}

/// @brief Repeat a low-bit pattern across the value width.
/// @param x Pattern source.
/// @param length Number of low bits to repeat.
/// @return Repeated pattern. Returns zero for lengths outside one through the value width.
template<detail::uint T>
[[nodiscard]] constexpr T bit_repeat(T x, int length) noexcept
{
    constexpr int n = std::numeric_limits<T>::digits;
    if ((length <= 0) || (length > n))
    {
        return T{0};
    }
#if MICROUTIL_STD_BIT_PERM
    return std::bit_repeat(x, length);
#else
    T r = 0;
    for (int i = 0; i < n; ++i)
    {
        if ((x >> (i % length)) & T{1})
        {
            r = static_cast<T>(r | (T{1} << i));
        }
    }
    return r;
#endif
}
// P3793 safe shifting: unsigned values, negative counts reverse direction.

/// @brief Shift an unsigned value left.
/// @param x Unsigned input.
/// @param n Shift count. Negative counts reverse direction.
/// @return Shifted value, or zero if the count magnitude reaches the bit width.
template<detail::uint T, std::integral S>
    requires(!std::same_as<S, bool>)
[[nodiscard]] constexpr T shl(T x, S n) noexcept
{
#if MICROUTIL_STD_SHIFT
    // Character counts need an integer type with matching signedness.
    using Count = std::conditional_t<std::is_signed_v<S>, std::make_signed_t<S>, std::make_unsigned_t<S>>;
    return std::shl(x, static_cast<Count>(n));
#else
    constexpr unsigned w = std::numeric_limits<T>::digits;
    using U              = std::make_unsigned_t<S>;
    if constexpr (std::is_signed_v<S>)
    {
        if (n < 0)
        {
            U k = U{0} - static_cast<U>(n);
            return (k >= w) ? T{0} : static_cast<T>(x >> k);
        }
    }
    U k = static_cast<U>(n);
    return (k >= w) ? T{0} : static_cast<T>(x << k);
#endif
}

/// @brief Shift an unsigned value right.
/// @param x Unsigned input.
/// @param n Shift count. Negative counts reverse direction.
/// @return Shifted value, or zero if the count magnitude reaches the bit width.
template<detail::uint T, std::integral S>
    requires(!std::same_as<S, bool>)
[[nodiscard]] constexpr T shr(T x, S n) noexcept
{
#if MICROUTIL_STD_SHIFT
    // Character counts need an integer type with matching signedness.
    using Count = std::conditional_t<std::is_signed_v<S>, std::make_signed_t<S>, std::make_unsigned_t<S>>;
    return std::shr(x, static_cast<Count>(n));
#else
    constexpr unsigned w = std::numeric_limits<T>::digits;
    using U              = std::make_unsigned_t<S>;
    if constexpr (std::is_signed_v<S>)
    {
        if (n < 0)
        {
            U k = U{0} - static_cast<U>(n);
            return (k >= w) ? T{0} : static_cast<T>(x << k);
        }
    }
    U k = static_cast<U>(n);
    return (k >= w) ? T{0} : static_cast<T>(x >> k);
#endif
}
}  // namespace microutil

#endif  // MICROUTIL_BIT_HPP
