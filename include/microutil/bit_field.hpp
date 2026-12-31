// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file bit_field.hpp
/// @brief Unsigned register values and contiguous fields.

#pragma once

#ifndef MICROUTIL_BIT_FIELD_HPP
#define MICROUTIL_BIT_FIELD_HPP

#include "bit.hpp"
#include <cstdint>
namespace microutil
{
/// @brief Select one bit, returning zero outside the value width.
template<detail::uint T>
[[nodiscard]] constexpr T bit_mask(std::uintmax_t position) noexcept
{
    return shl(T{1}, position);
}

/// @brief Select the lowest width bits, saturating at the type width.
template<detail::uint T>
[[nodiscard]] constexpr T low_mask(std::uintmax_t width) noexcept
{
    return (width >= std::numeric_limits<T>::digits) ? std::numeric_limits<T>::max()
                                                     : static_cast<T>((T{1} << width) - 1);
}

/// @brief Select a field starting at the zero-based low bit. Invalid or empty fields yield zero.
template<detail::uint T>
[[nodiscard]] constexpr T field_mask(std::uintmax_t offset, std::uintmax_t width) noexcept
{
    constexpr std::uintmax_t bits = std::numeric_limits<T>::digits;
    return ((offset >= bits) || (width > (bits - offset))) ? T{0} : shl(low_mask<T>(width), offset);
}

/// @brief Right-align the selected field. Invalid fields yield zero.
template<detail::uint T>
[[nodiscard]] constexpr T field_extract(T value, std::uintmax_t offset, std::uintmax_t width) noexcept
{
    return shr(static_cast<T>(value & field_mask<T>(offset, width)), offset);
}

/// @brief Replace a field with the low bits of field. Invalid fields leave value unchanged.
template<detail::uint T>
[[nodiscard]] constexpr T field_insert(T value, T field, std::uintmax_t offset, std::uintmax_t width) noexcept
{
    const T mask = field_mask<T>(offset, width);
    return static_cast<T>((value & ~mask) | (shl(field, offset) & mask));
}

/// @brief Check if an unsigned field value needs at most width bits.
template<detail::uint T>
[[nodiscard]] constexpr bool field_fits(T value, std::uintmax_t width) noexcept
{
    return value <= low_mask<T>(width);
}

/// @brief Interpret low bits as a two's-complement value. Invalid widths return zero.
template<std::signed_integral T, detail::uint U>
[[nodiscard]] constexpr T sign_extend(U value, std::uintmax_t width) noexcept
{
    using V = std::make_unsigned_t<T>;
    if ((width == 0) || (width > std::numeric_limits<U>::digits) || (width > std::numeric_limits<V>::digits))
    {
        return 0;
    }
    const V mask = low_mask<V>(width);
    const V bits = static_cast<V>(value) & mask;
    return ((bits & bit_mask<V>(width - 1)) != 0) ? static_cast<T>(bits | static_cast<V>(~mask)) : static_cast<T>(bits);
}

/// @brief Test whether every selected bit is set, including an empty selection.
template<detail::uint T>
[[nodiscard]] constexpr bool has_all_bits(T value, T mask) noexcept
{
    return (value & mask) == mask;
}
/// @brief Test whether at least one selected bit is set.
template<detail::uint T>
[[nodiscard]] constexpr bool has_any_bits(T value, T mask) noexcept
{
    return (value & mask) != 0;
}
/// @brief Test whether every selected bit is clear.
template<detail::uint T>
[[nodiscard]] constexpr bool has_no_bits(T value, T mask) noexcept
{
    return !has_any_bits(value, mask);
}
/// @brief Count low zero bits. An empty mask returns the type width.
template<detail::uint T>
[[nodiscard]] constexpr unsigned mask_offset(T mask) noexcept
{
    return static_cast<unsigned>(std::countr_zero(mask));
}
/// @brief Count selected bits. This is the field width for contiguous masks.
template<detail::uint T>
[[nodiscard]] constexpr unsigned mask_width(T mask) noexcept
{
    return static_cast<unsigned>(std::popcount(mask));
}
/// @brief Check for a single nonempty run of set bits.
template<detail::uint T>
[[nodiscard]] constexpr bool is_contiguous_mask(T mask) noexcept
{
    return (mask != 0) && (shr(mask, mask_offset(mask)) == low_mask<T>(mask_width(mask)));
}
/// @brief Extract a contiguous field or return zero for an invalid mask.
template<detail::uint T>
[[nodiscard]] constexpr T field_extract_masked(T value, T mask) noexcept
{
    return is_contiguous_mask(mask) ? shr(static_cast<T>(value & mask), mask_offset(mask)) : T{0};
}
/// @brief Align the low bits to a contiguous field. Invalid masks yield zero.
template<detail::uint T>
[[nodiscard]] constexpr T field_prepare(T mask, T field) noexcept
{
    return is_contiguous_mask(mask) ? static_cast<T>(shl(field, mask_offset(mask)) & mask) : T{0};
}
/// @brief Replace a contiguous field. Invalid masks leave the input unchanged.
template<detail::uint T>
[[nodiscard]] constexpr T field_insert_masked(T value, T mask, T field) noexcept
{
    return is_contiguous_mask(mask) ? field_insert(value, field, mask_offset(mask), mask_width(mask)) : value;
}
/// @brief Set selected value bits without accessing hardware.
template<detail::uint T>
[[nodiscard]] constexpr T set_bits(T value, T mask) noexcept
{
    return static_cast<T>(value | mask);
}
/// @brief Clear selected value bits without accessing hardware.
template<detail::uint T>
[[nodiscard]] constexpr T clear_bits(T value, T mask) noexcept
{
    return static_cast<T>(value & ~mask);
}
/// @brief Invert selected value bits without accessing hardware.
template<detail::uint T>
[[nodiscard]] constexpr T toggle_bits(T value, T mask) noexcept
{
    return static_cast<T>(value ^ mask);
}
/// @brief Test for exactly one set bit.
template<detail::uint T>
[[nodiscard]] constexpr bool is_one_hot(T value) noexcept
{
    return std::has_single_bit(value);
}
}  // namespace microutil

#endif  // MICROUTIL_BIT_FIELD_HPP
