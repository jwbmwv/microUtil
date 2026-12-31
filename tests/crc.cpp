// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

#include <microutil/crc.hpp>

namespace
{
using namespace microutil::crc;
constexpr std::uint8_t digits[]{49, 50, 51, 52, 53, 54, 55, 56, 57};

template<strategy Mode>
constexpr bool vectors()
{
    return crc8_smbus<Mode>::compute(digits) == 0xf4 && crc16_arc<Mode>::compute(digits) == 0xbb3d &&
           crc16_ccitt_false<Mode>::compute(digits) == 0x29b1 && crc32_iso_hdlc<Mode>::compute(digits) == 0xcbf43926 &&
           crc32c<Mode>::compute(digits) == 0xe3069283 &&
           crc64_ecma_182<Mode>::compute(digits) == 0x6c40df5f0b497347ULL;
}
static_assert(vectors<strategy::bitwise>());
static_assert(vectors<strategy::nibble>());
static_assert(vectors<strategy::byte>());
using custom = calculator<std::uint8_t, 0x07, 0x12, true, false, 0x55>;
static_assert(custom::compute(std::array{std::byte{0x48}}) == 0x55);
using reverse_only = calculator<std::uint8_t, 0x07, 0x12, false, true, 0x55>;
static_assert(reverse_only{}.value() == (0x48 ^ 0x55));
static_assert(crc16_ccitt_false<>{}.value() == 0xffff);

template<template<strategy> class Algorithm>
bool splits(std::span<const std::uint8_t> data)
{
    const auto expected = Algorithm<strategy::bitwise>::compute(data);
    for (std::size_t i = 0; i <= data.size(); ++i)
    {
        Algorithm<strategy::nibble> crc;
        crc.update(data.first(i));
        if (crc.value() != Algorithm<strategy::byte>::compute(data.first(i)))
        {
            return false;
        }
        crc.update(std::as_bytes(data.subspan(i)));
        if (crc.value() != expected)
        {
            return false;
        }
        crc.reset();
        if (crc.value() != Algorithm<strategy::bitwise>{}.value())
        {
            return false;
        }
    }
    return true;
}
}  // namespace
int main()
{
    std::array<std::uint8_t, 256> data{};
    for (std::size_t i = 0; i < data.size(); ++i)
    {
        data[i] = static_cast<std::uint8_t>(i);
    }
    return splits<crc8_smbus>(data) && splits<crc16_arc>(data) && splits<crc16_ccitt_false>(data) &&
                   splits<crc32_iso_hdlc>(data) && splits<crc32c>(data) && splits<crc64_ecma_182>(data)
               ? 0
               : 1;
}
