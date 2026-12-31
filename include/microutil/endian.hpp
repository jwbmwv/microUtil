// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file endian.hpp
/// @brief Fixed-size unaligned byte serialization.

#pragma once

#ifndef MICROUTIL_ENDIAN_HPP
#define MICROUTIL_ENDIAN_HPP

#include "bit_field.hpp"
#include <cstddef>
#include <cstdint>
#include <span>
namespace microutil
{
/// @brief Convert between native and little-endian order on uniform-endian targets.
template<detail::uint T>
[[nodiscard]] constexpr T host_to_le(T value) noexcept
{
    static_assert((std::endian::native == std::endian::little) || (std::endian::native == std::endian::big));
    return (std::endian::native == std::endian::little) ? value : microutil::byteswap(value);
}
/// @brief Convert between native and big-endian order on uniform-endian targets.
template<detail::uint T>
[[nodiscard]] constexpr T host_to_be(T value) noexcept
{
    static_assert((std::endian::native == std::endian::little) || (std::endian::native == std::endian::big));
    return (std::endian::native == std::endian::big) ? value : microutil::byteswap(value);
}
namespace detail
{
/// @brief Assemble a fixed number of octets in wire order.
template<uint T, bool Little, std::size_t N>
constexpr T read_octets(std::span<const std::byte, N> bytes) noexcept
{
    static_assert((CHAR_BIT == 8) && (N <= sizeof(T)));
    T value{};
    for (std::size_t i = 0; i < N; ++i)
    {
        const auto index = Little ? ((N - 1) - i) : i;
        value            = static_cast<T>(shl(value, 8) | std::to_integer<T>(bytes[index]));
    }
    return value;
}
/// @brief Write unsigned octets without unaligned pointer casts.
template<bool Little, uint T, std::size_t N>
constexpr void write_octets(std::span<std::byte, N> bytes, T value) noexcept
{
    static_assert((CHAR_BIT == 8) && (N <= sizeof(T)));
    for (std::size_t i = 0; i < N; ++i)
    {
        const auto index = Little ? i : ((N - 1) - i);
        bytes[index]     = static_cast<std::byte>(value);
        value            = shr(value, 8);
    }
}
}  // namespace detail
/// @brief Read a little-endian unsigned integer from exactly sizeof(T) bytes.
template<detail::uint T>
[[nodiscard]] constexpr T load_le(std::span<const std::byte, sizeof(T)> bytes) noexcept
{
    return detail::read_octets<T, true>(bytes);
}
/// @brief Read a big-endian unsigned integer from exactly sizeof(T) bytes.
template<detail::uint T>
[[nodiscard]] constexpr T load_be(std::span<const std::byte, sizeof(T)> bytes) noexcept
{
    return detail::read_octets<T, false>(bytes);
}
/// @brief Store an unsigned integer least significant octet first.
template<detail::uint T>
constexpr void store_le(std::span<std::byte, sizeof(T)> bytes, T value) noexcept
{
    detail::write_octets<true>(bytes, value);
}
/// @brief Store an unsigned integer most significant octet first.
template<detail::uint T>
constexpr void store_be(std::span<std::byte, sizeof(T)> bytes, T value) noexcept
{
    detail::write_octets<false>(bytes, value);
}
/// @brief Decode three least-significant-first octets.
[[nodiscard]] constexpr std::uint32_t load_u24_le(std::span<const std::byte, 3> bytes) noexcept
{
    return detail::read_octets<std::uint32_t, true>(bytes);
}
/// @brief Decode three most-significant-first octets.
[[nodiscard]] constexpr std::uint32_t load_u24_be(std::span<const std::byte, 3> bytes) noexcept
{
    return detail::read_octets<std::uint32_t, false>(bytes);
}
/// @brief Decode a signed big-endian two's-complement 24-bit sample.
[[nodiscard]] constexpr std::int32_t load_i24_be(std::span<const std::byte, 3> bytes) noexcept
{
    return sign_extend<std::int32_t>(load_u24_be(bytes), 24);
}
/// @brief Decode a signed little-endian 24-bit sample.
[[nodiscard]] constexpr std::int32_t load_i24_le(std::span<const std::byte, 3> bytes) noexcept
{
    return sign_extend<std::int32_t>(load_u24_le(bytes), 24);
}
/// @brief Read N LE octets and zero-extend the result.
template<detail::uint T, std::size_t N>
    requires(N > 0 && N <= sizeof(T))
[[nodiscard]] constexpr T load_le_n(std::span<const std::byte, N> bytes) noexcept
{
    return detail::read_octets<T, true>(bytes);
}
/// @brief Store the low N octets in LE order.
template<std::size_t N, detail::uint T>
    requires(N > 0 && N <= sizeof(T))
constexpr void store_le_n(std::span<std::byte, N> bytes, T value) noexcept
{
    detail::write_octets<true>(bytes, value);
}
/// @brief Read the leading LE integer, returning true without changing out on a short buffer.
template<detail::uint T>
[[nodiscard]] constexpr bool checked_load_le(std::span<const std::byte> bytes, T& out) noexcept
{
    if (bytes.size() < sizeof(T))
    {
        return true;
    }
    out = load_le<T>(bytes.first<sizeof(T)>());
    return false;
}
/// @brief Write the leading LE integer, returning true without writes on a short buffer.
template<detail::uint T>
[[nodiscard]] constexpr bool checked_store_le(std::span<std::byte> bytes, T value) noexcept
{
    if (bytes.size() < sizeof(T))
    {
        return true;
    }
    store_le(bytes.first<sizeof(T)>(), value);
    return false;
}
/// @brief Store the low 24 bits in LE order.
constexpr void store_i24_le(std::span<std::byte, 3> bytes, std::int32_t value) noexcept
{
    store_le_n<3>(bytes, static_cast<std::uint32_t>(value));
}
/// @brief Store the low 24 bits in LE order.
constexpr void store_u24_le(std::span<std::byte, 3> bytes, std::uint32_t value) noexcept
{
    store_le_n<3>(bytes, static_cast<std::uint32_t>(value));
}
/// @brief Read N BE octets and zero-extend the result.
template<detail::uint T, std::size_t N>
    requires(N > 0 && N <= sizeof(T))
[[nodiscard]] constexpr T load_be_n(std::span<const std::byte, N> bytes) noexcept
{
    return detail::read_octets<T, false>(bytes);
}
/// @brief Store the low N octets in BE order.
template<std::size_t N, detail::uint T>
    requires(N > 0 && N <= sizeof(T))
constexpr void store_be_n(std::span<std::byte, N> bytes, T value) noexcept
{
    detail::write_octets<false>(bytes, value);
}
/// @brief Read the leading BE integer, returning true without changing out on a short buffer.
template<detail::uint T>
[[nodiscard]] constexpr bool checked_load_be(std::span<const std::byte> bytes, T& out) noexcept
{
    if (bytes.size() < sizeof(T))
    {
        return true;
    }
    out = load_be<T>(bytes.first<sizeof(T)>());
    return false;
}
/// @brief Write the leading BE integer, returning true without writes on a short buffer.
template<detail::uint T>
[[nodiscard]] constexpr bool checked_store_be(std::span<std::byte> bytes, T value) noexcept
{
    if (bytes.size() < sizeof(T))
    {
        return true;
    }
    store_be(bytes.first<sizeof(T)>(), value);
    return false;
}
/// @brief Store the low 24 bits in BE order.
constexpr void store_i24_be(std::span<std::byte, 3> bytes, std::int32_t value) noexcept
{
    store_be_n<3>(bytes, static_cast<std::uint32_t>(value));
}
/// @brief Store the low 24 bits in BE order.
constexpr void store_u24_be(std::span<std::byte, 3> bytes, std::uint32_t value) noexcept
{
    store_be_n<3>(bytes, static_cast<std::uint32_t>(value));
}
}  // namespace microutil

#endif  // MICROUTIL_ENDIAN_HPP
