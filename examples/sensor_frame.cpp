// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file sensor_frame.cpp
/// @brief Decode a signed sample and timestamp without alignment assumptions.
#include <microutil/util.hpp>
#include <array>
#include <cstdint>
#include <span>

namespace
{
struct sample
{
    std::int32_t  value;
    std::uint32_t ticks;
};
/// @brief Decode one seven-byte record, preserving out on a short input.
/// @param frame Signed big-endian 24-bit reading followed by a little-endian 32-bit timer.
/// @param[out] out Decoded record on success.
/// @return True when a complete record was available.
constexpr bool decode(std::span<const std::byte> frame, sample& out) noexcept
{
    if (frame.size() < 7)
    {
        return false;
    }
    out = {microutil::load_i24_be(frame.first<3>()), microutil::load_le<std::uint32_t>(frame.subspan<3, 4>())};
    return true;
}
}  // namespace
/// @brief Check a short read, signed decoding and a timer wrap.
int main()
{
    std::array<std::byte, 7> frame{};
    auto                     buffer = std::span{frame};
    microutil::store_i24_be(buffer.first<3>(), -1234);
    microutil::store_le(buffer.subspan<3, 4>(), std::uint32_t{16});
    sample reading{};
    if (decode(buffer.first<6>(), reading) || !decode(buffer, reading))
    {
        return 1;
    }
    const auto delta = microutil::elapsed_bits<24>(reading.ticks, std::uint32_t{0xFFFFF0});
    return ((reading.value == -1234) && (microutil::ticks_to_us(delta, 32000) == 1000)) ? 0 : 2;
}
