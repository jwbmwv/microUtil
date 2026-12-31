// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file embedded.cpp
/// @brief Embedded utility contracts and property tests.
#include <microutil/util.hpp>
#include <array>
#include <cstdint>
#include <limits>

namespace
{
using namespace microutil;
using U         = std::uint64_t;
constexpr U top = std::numeric_limits<U>::max();
static_assert(bit_mask<U>(64) == 0 && bit_mask<U>(63) == (U{1} << 63));
static_assert(low_mask<U>(64) == top && low_mask<U>(0) == 0);
static_assert(field_mask<U>(63, 2) == 0 && field_mask<U>(0, 64) == top);
static_assert(field_insert(42U, 0U, 32, 1) == 42 && field_insert(0U, 15U, 4, 2) == 48);
static_assert(field_extract(0xABCDU, 8, 4) == 11 && field_extract(1U, 64, 1) == 0);
static_assert(!field_fits(16U, 4) && field_fits(0U, 0));
static_assert(sign_extend<std::int16_t>(0xFFFU, 12) == -1 && sign_extend<int>(1U, 0) == 0);
static_assert(has_all_bits(7U, 3U) && has_any_bits(1U, 3U) && has_no_bits(7U, 0U));
static_assert(is_aligned(12U, 3U) && !is_aligned(0U, 0U) && align_down(11U, 3U) == 9);
static_assert(alignment_padding(11U, 3U) == 1 && alignment_padding(12U, 3U) == 0);
static_assert(range_within(top, U{0}, top) && !range_within(top, U{1}, top));
static_assert(ranges_overlap(top, U{1}, top, U{1}) && !ranges_overlap(0U, 1U, 1U, 1U));
static_assert(!ranges_overlap(top, U{2}, top, U{1}) && !ranges_overlap(0U, 0U, 0U, 1U));
static_assert(saturate_cast<unsigned>(-3) == 0 && saturate_cast<std::int8_t>(top) == 127);
static_assert(unsigned_abs(std::numeric_limits<std::int64_t>::min()) == (U{1} << 63));
static_assert(abs_diff(std::numeric_limits<std::int64_t>::min(), std::numeric_limits<std::int64_t>::max()) == top);
static_assert(elapsed(U{0}, top) == 1 && has_elapsed(U{2}, top, U{3}));
static_assert(counter_before(top, U{0}) && counter_after(U{0}, top) && !counter_before(U{0}, U{1} << 63));
static_assert(previous_index(0U, 3U) == 2 && next_index<3>(2) == 0);
static_assert(advance_index(top - 1, top - 1, top) == top - 2 && circular_distance(4U, 1U, 5U) == 2);
static_assert(round_div(top, U{2}) == (U{1} << 63) && div_round_nearest(7U, 3U) == 2);
static_assert(round_up_multiple(9U, 7U) == 14 && round_down_multiple(9U, 7U) == 7);
static_assert(integer_sqrt(top) == 0xFFFFFFFFU && integer_sqrt(0U) == 0);
static_assert(mul_div(top, top, top) == top && mul_div(top, top, U{1}) == top);
static_assert(scale_range(5U, 0U, 10U, 100U, 0U) == 50 && scale_range(15U, 0U, 10U, 1U, 7U) == 7);
/// @brief Verify that failure preserves the destination.
constexpr bool failures() noexcept
{
    int            value  = 7;
    U              result = 9;
    std::size_t    size   = 1;
    constexpr auto low    = std::numeric_limits<int>::min();
    return checked_align_up(top, U{2}, result) && checked_align_up(top, U{0}, result) &&
           checked_size_bytes<U>(std::numeric_limits<std::size_t>::max(), size) && (size == 1) &&
           checked_cast(top, value) && checked_negate(low, value) && checked_div(low, -1, value) &&
           checked_div(1, 0, value) && checked_mul_add(low, 2, 1, value) && (value == 7) &&
           checked_mul_div(top, top, U{0}, result) && checked_mul_div(top, top, top - 1, result) && (result == 9) &&
           !checked_mul_div(top, top - 1, top, result) && (result == (top - 1));
}
static_assert(failures());
/// @brief Exercise byte order on unaligned fixed-length slices.
constexpr bool wire() noexcept
{
    std::array<std::byte, 5> data{};
    auto                     bytes = std::span{data}.subspan<1, 4>();
    store_be(bytes, std::uint32_t{0x80000102});
    const auto sample = bytes.first<3>();
    if ((load_be<std::uint32_t>(bytes) != 0x80000102U) || (load_le<std::uint32_t>(bytes) != 0x02010080U) ||
        (load_u24_le(sample) != 0x010080U) || (load_u24_be(sample) != 0x800001U) || (load_i24_be(sample) != -8388607))
    {
        return false;
    }
    store_le(bytes, std::uint32_t{0x11223344});
    return (bytes[0] == std::byte{0x44}) && (load_le<std::uint32_t>(bytes) == 0x11223344U) &&
           (host_to_le(host_to_be(std::uint32_t{0x11223344})) == 0x44332211U);
}
static_assert(wire());
}  // namespace
/// @brief Compare small integer calculations to wider reference arithmetic.
int main()
{
    for (unsigned x = 0; x < 256; ++x)
    {
        auto           a    = static_cast<std::uint8_t>(x);
        const unsigned root = integer_sqrt(a);
        if (((root * root) > x) || (((root + 1) * (root + 1)) <= x))
        {
            return 1;
        }
        for (unsigned y = 0; y < 256; ++y)
        {
            auto b = static_cast<std::uint8_t>(y);
            if (elapsed(a, b) != ((x + 256 - y) % 256))
            {
                return 2;
            }
            for (unsigned divisor : {1U, 2U, 7U, 127U, 254U, 255U})
            {
                const unsigned expected = (x * y) / divisor;
                std::uint8_t   out      = 13;
                const bool     failed   = checked_mul_div(a, b, static_cast<std::uint8_t>(divisor), out);
                if ((failed != (expected > 255)) || (out != (failed ? 13U : expected)))
                {
                    return 3;
                }
            }
        }
    }
    return 0;
}
