// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file crc.hpp
/// @brief Portable, allocation-free CRC calculators.
#pragma once
#ifndef MICROUTIL_CRC_HPP
#define MICROUTIL_CRC_HPP

#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>

namespace microutil::crc
{
/// @brief Select the number of bits processed per step.
enum class strategy
{
    bitwise,
    nibble,
    byte
};

/// @brief Streaming CRC with a normal, most-significant-bit-first register.
/// @tparam T Unsigned register type with 8, 16, 32 or 64 value bits.
/// @tparam Polynomial Normal polynomial with the leading term omitted.
/// @tparam Initial Starting register before processing input.
/// @tparam ReflectInput Reverse the bits within each input octet.
/// @tparam ReflectOutput Reverse the final register before applying XorOut.
/// @tparam XorOut Mask applied when reading the result.
/// @tparam Mode Processing strategy and lookup table size.
template<std::unsigned_integral T, T Polynomial, T Initial, bool ReflectInput, bool ReflectOutput, T XorOut,
         strategy Mode = strategy::bitwise>
class calculator
{
    static constexpr unsigned width = std::numeric_limits<T>::digits;
    static_assert(width == 8 || width == 16 || width == 32 || width == 64);
    static_assert(Mode == strategy::bitwise || Mode == strategy::nibble || Mode == strategy::byte);
    T state_ = Initial;

    static constexpr T advance(T value) noexcept
    {
        const bool high = (value >> (width - 1)) != 0;
        return static_cast<T>((value << 1) ^ (high ? Polynomial : T{}));
    }

    static constexpr auto make_table() noexcept
    {
        constexpr unsigned        bits = Mode == strategy::byte ? 8 : 4;
        std::array<T, 1U << bits> entries{};
        for (std::size_t i = 0; i < entries.size(); ++i)
        {
            T value = static_cast<T>(static_cast<T>(i) << (width - bits));
            for (unsigned j = 0; j < bits; ++j)
            {
                value = advance(value);
            }
            entries[i] = value;
        }
        return entries;
    }

    // Only table-based updates instantiate this member.
    static constexpr auto table = make_table();

    constexpr void consume(std::uint8_t octet) noexcept
    {
        if constexpr (ReflectInput)
        {
            unsigned x = octet;
            x          = ((x & 0x55U) << 1) | ((x >> 1) & 0x55U);
            x          = ((x & 0x33U) << 2) | ((x >> 2) & 0x33U);
            octet      = static_cast<std::uint8_t>((x << 4) | (x >> 4));
        }
        state_ ^= static_cast<T>(static_cast<T>(octet) << (width - 8));
        if constexpr (Mode == strategy::bitwise)
        {
            for (unsigned i = 0; i < 8; ++i)
            {
                state_ = advance(state_);
            }
        }
        else
        {
            constexpr unsigned bits = Mode == strategy::byte ? 8 : 4;
            for (unsigned i = 0; i < 8; i += bits)
            {
                const auto index = static_cast<std::size_t>(state_ >> (width - bits));
                state_           = static_cast<T>((state_ << bits) ^ table[index]);
            }
        }
    }

public:
    /// @brief Restore the initial register.
    constexpr void reset() noexcept { state_ = Initial; }

    /// @brief Append a chunk in span order.
    /// @param input Octets borrowed only during this call.
    constexpr void update(std::span<const std::byte> input) noexcept
    {
        for (auto octet : input)
        {
            consume(std::to_integer<std::uint8_t>(octet));
        }
    }

    /// @brief Append unsigned octets in span order.
    /// @param input Octets borrowed only during this call.
    constexpr void update(std::span<const std::uint8_t> input) noexcept
    {
        for (auto octet : input)
        {
            consume(octet);
        }
    }

    /// @brief Read the finalized checksum without changing the register.
    [[nodiscard]] constexpr T value() const noexcept
    {
        T result = state_;
        if constexpr (ReflectOutput)
        {
            result = 0;
            for (unsigned i = 0; i < width; ++i)
            {
                result = static_cast<T>((result << 1) | ((state_ >> i) & T{1}));
            }
        }
        return static_cast<T>(result ^ XorOut);
    }

    /// @brief Compute a checksum starting from the initial register.
    /// @param input Octets borrowed only during this call.
    [[nodiscard]] static constexpr T compute(std::span<const std::byte> input) noexcept
    {
        calculator crc;
        crc.update(input);
        return crc.value();
    }

    /// @brief Compute a checksum over unsigned octets.
    /// @param input Octets borrowed only during this call.
    [[nodiscard]] static constexpr T compute(std::span<const std::uint8_t> input) noexcept
    {
        calculator crc;
        crc.update(input);
        return crc.value();
    }
};

template<strategy Mode = strategy::bitwise>
using crc8_smbus = calculator<std::uint8_t, 0x07, 0, false, false, 0, Mode>;
template<strategy Mode = strategy::bitwise>
using crc16_arc = calculator<std::uint16_t, 0x8005, 0, true, true, 0, Mode>;
template<strategy Mode = strategy::bitwise>
using crc16_ccitt_false = calculator<std::uint16_t, 0x1021, 0xffff, false, false, 0, Mode>;
template<strategy Mode = strategy::bitwise>
using crc32_iso_hdlc = calculator<std::uint32_t, 0x04c11db7, 0xffffffff, true, true, 0xffffffff, Mode>;
template<strategy Mode = strategy::bitwise>
using crc32c = calculator<std::uint32_t, 0x1edc6f41, 0xffffffff, true, true, 0xffffffff, Mode>;
template<strategy Mode = strategy::bitwise>
using crc64_ecma_182 = calculator<std::uint64_t, 0x42f0e1eba9ea3693ULL, 0, false, false, 0, Mode>;
}  // namespace microutil::crc
#endif
