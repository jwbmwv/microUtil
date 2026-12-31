// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file checked_ops.hpp
/// @brief Checked integer operations and bounds validation.

#pragma once

#ifndef MICROUTIL_CHECKED_OPS_HPP
#define MICROUTIL_CHECKED_OPS_HPP

#include "bit_field.hpp"
#include "scaling.hpp"
#include <span>
namespace microutil
{
/// @brief Divide upward. Return true on a zero divisor.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool checked_ceil_div(T a, T b, T& out) noexcept
{
    return checked_mul_div_ceil(a, T{1}, b, out);
}
/// @brief Divide to nearest with ties upward. Return true on a zero divisor.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool checked_round_div(T a, T b, T& out) noexcept
{
    return checked_mul_div_nearest(a, T{1}, b, out);
}
/// @brief Round upward, rejecting zero multiples and overflow.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool checked_round_up_multiple(T value, T multiple, T& out) noexcept
{
    return checked_align_up(value, multiple, out);
}
/// @brief Reject invalid shift counts and any loss of high bits.
template<detail::uint T>
[[nodiscard]] constexpr bool checked_shift_left(T value, std::uintmax_t count, T& out) noexcept
{
    if ((count >= std::numeric_limits<T>::digits) || (value > shr(std::numeric_limits<T>::max(), count)))
    {
        return true;
    }
    out = shl(value, count);
    return false;
}
/// @brief Return true when the magnitude cannot fit the input type.
template<detail::checked_int T>
[[nodiscard]] constexpr bool checked_abs(T value, T& out) noexcept
{
    if constexpr (std::is_signed_v<T>)
    {
        if (value < 0)
        {
            return checked_negate(value, out);
        }
    }
    out = value;
    return false;
}
/// @brief Sum in order, rejecting any intermediate overflow. Empty input yields zero.
template<detail::checked_int T>
[[nodiscard]] constexpr bool checked_sum(std::span<const std::type_identity_t<T>> values, T& out) noexcept
{
    T result{};
    for (const T v : values)
    {
        if (checked_add(result, v, result))
        {
            return true;
        }
    }
    out = result;
    return false;
}
/// @brief Multiply in order, rejecting any intermediate overflow. Empty input yields one.
template<detail::checked_int T>
[[nodiscard]] constexpr bool checked_product(std::span<const std::type_identity_t<T>> values, T& out) noexcept
{
    T result = 1;
    for (const T v : values)
    {
        if (checked_mul(result, v, result))
        {
            return true;
        }
    }
    out = result;
    return false;
}
/// @brief Reject empty or invalid fields and values that would be truncated.
template<detail::uint T>
[[nodiscard]] constexpr bool checked_field_insert(T value, T field, std::uintmax_t offset, std::uintmax_t width,
                                                  T& out) noexcept
{
    if ((field_mask<T>(offset, width) == 0) || !field_fits(field, width))
    {
        return true;
    }
    out = field_insert(value, field, offset, width);
    return false;
}
/// @brief Reject zero widths and widths larger than either representation.
template<std::signed_integral T, detail::uint U>
[[nodiscard]] constexpr bool checked_sign_extend(U value, std::uintmax_t width, T& out) noexcept
{
    if ((width == 0) || (width > std::numeric_limits<U>::digits) ||
        (width > std::numeric_limits<std::make_unsigned_t<T>>::digits))
    {
        return true;
    }
    out = sign_extend<T>(value, width);
    return false;
}
/// @brief Find the smallest representable power of two at least value. Zero maps to one.
template<detail::uint T>
[[nodiscard]] constexpr bool checked_bit_ceil(T value, T& out) noexcept
{
    if (value > std::bit_floor(std::numeric_limits<T>::max()))
    {
        return true;
    }
    out = std::bit_ceil(value);
    return false;
}
/// @brief Compute base plus index times stride and reject offsets outside the buffer.
template<detail::unsigned_count T>
[[nodiscard]] constexpr bool checked_offset(T index, T stride, T base, T capacity, T& out) noexcept
{
    T pos{};
    if (checked_mul_add(index, stride, base, pos) || (pos >= capacity))
    {
        return true;
    }
    out = pos;
    return false;
}
}  // namespace microutil

#endif  // MICROUTIL_CHECKED_OPS_HPP
