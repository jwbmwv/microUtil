// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file contracts.cpp
/// @brief Embedded extension contracts.
#include <microutil/util.hpp>
#include <array>
#include <algorithm>
#include <cstdint>
#include <limits>
namespace
{
using namespace microutil;
using U            = std::uint64_t;
constexpr auto top = std::numeric_limits<U>::max();
static_assert(elapsed_bits<24>(16U, 0xFFFFF0U) == 32U && has_elapsed_bits<24>(16U, 0xFFFFF0U, 32U));
static_assert(extend_counter<24>(0x1FFFFFFULL, 2U) == 0x2000002ULL);
static_assert(elapsed_down(98U, 2U, 100U) == 4 && elapsed_down(0U, 4U) == 4 && elapsed_modulo(2U, 98U, 100U) == 4);
static_assert(counter_delta(0U, 1U) == -1);
static_assert(ticks_to_ms(1, 3) == 333);
static_assert(ticks_to_ms(1, 3, rounding_mode::toward_positive_infinity) == 334);
static_assert(ticks_to_ms(1, 16, rounding_mode::nearest) == 63);
static_assert(ms_to_ticks(1, 32'768) == 33);
static_assert(ms_to_ticks(1, 32'768, rounding_mode::toward_zero) == 32);
static_assert(ms_to_ticks(1, 500, rounding_mode::nearest) == 1);
static_assert(ticks_to_ms(0, 1) == 0 && ms_to_ticks(0, 1) == 0);
static_assert(ticks_to_ms(0, 0) == top && ms_to_ticks(0, 0) == top);
static_assert(ticks_to_ms(top, 1) == top && ms_to_ticks(top, 1'001) == top);
static_assert(ticks_to_ms(top - 1, 1'000) == top - 1 && ms_to_ticks(top - 1, 1'000) == top - 1);
static_assert(ticks_to_ns(1, 3) == 333333333 && ticks_to_us(1, 32768) == 30);
static_assert(ns_to_ticks(1, 32768) == 1 && us_to_ticks(100, 48000000) == 4800 && us_to_ticks(1, 0) == top);
static_assert(frequency_to_period(1000) == 1000000 && period_to_frequency(1000000) == 1000);
static_assert(frequency_error_ppm(999, 1000) == -1000 && frequency_error_ppm(1001, 1000) == 1000);
static_assert(is_contiguous_mask(0xF0U) && !is_contiguous_mask(0xA0U) && !is_contiguous_mask(0U));
static_assert(mask_offset(0xF0U) == 4 && mask_width(0xF0U) == 4 && field_prepare(0xF0U, 5U) == 0x50U);
static_assert(field_insert_masked(0xFFU, 0x30U, 1U) == 0xDFU && field_extract_masked(0xABU, 0xF0U) == 10);
static_assert(field_insert_masked(3U, 5U, 2U) == 3 && field_extract_masked(7U, 5U) == 0);
static_assert(set_bits(1U, 2U) == 3 && clear_bits(7U, 3U) == 4 && toggle_bits(7U, 6U) == 1 && is_one_hot(4U));
static_assert(page_index(11U, 4U) == 2 && page_offset(11U, 4U) == 3 && pages_required(9U, 4U) == 3);
static_assert(bytes_until_boundary(8U, 4U) == 4 && !crosses_boundary(8U, 4U, 4U) && crosses_boundary(8U, 5U, 4U));
static_assert(range_contains(2U, 5U, 3U, 4U) && !range_contains(2U, 5U, 3U, 5U) && is_power_of_two_aligned(32U, 8U));
static_assert(classify_ranges(2U, 0U, 2U, 3U) == range_relation::invalid);
static_assert(integer_log2_floor(9U) == 3 && integer_log2_ceil(9U) == 4 && bits_for_count(256U) == 8);
static_assert(bits_required(0U) == 0 && bytes_required(256U) == 2 && round_to_multiple(15U, 10U) == 20 &&
              midpoint(1, 5) == 3);
constexpr int low  = std::numeric_limits<int>::min();
constexpr int high = std::numeric_limits<int>::max();
static_assert(saturating_abs(low) == high && mul_div_signed(low, -1, 1) == high && mul_div_signed(low, 1, 1) == low);
static_assert(mul_div_signed(-5, 1, 2, rounding_mode::nearest) == -3 &&
              mul_div_signed(-5, 1, 2, rounding_mode::toward_positive_infinity) == -2);
static_assert(mul_div_signed(-5, 1, 2, rounding_mode::toward_negative_infinity) == -3);
static_assert(scale_range_signed(0, low, high, low, high) == 0 && scale_range_signed(0, low, high, high, low) == -1);
enum class Mode
{
    low,
    mid,
    high
};
static_assert(enum_in_range(Mode::mid, Mode::low, Mode::high) && !enum_in_range(Mode::high, Mode::low, Mode::mid));
static_assert(type_bit_width<std::uint16_t> == 16 && is_complete_type<int>::value && !complete_type<void> &&
              !dependent_false_v<int>);
/// @brief Verify checked success, rejection and unchanged outputs.
constexpr bool checked()
{
    unsigned                          v    = 9;
    unsigned                          size = 1;
    int                               s    = 0;
    constexpr std::array<unsigned, 3> nums{2, 3, 4};
    constexpr std::array<unsigned, 2> overflow{std::numeric_limits<unsigned>::max(), 2};
    U                                 wide = 1;
    return checked_abs(low, s) && checked_ceil_div(5U, 0U, v) && checked_round_div(5U, 0U, v) &&
           checked_shift_left(2U, 31, v) && checked_field_insert(0U, 8U, 0, 3, v) && checked_sign_extend(7U, 0, s) &&
           checked_bit_ceil(std::numeric_limits<unsigned>::max(), v) && checked_offset(3U, 2U, 1U, 7U, v) &&
           checked_product(overflow, v) && checked_sum(overflow, v) && checked_round_up_multiple(8U, 0U, v) &&
           (v == 9) && !checked_sum(nums, v) && (v == 9) && !checked_product(nums, v) && (v == 24) &&
           !checked_bit_ceil(33U, v) && (v == 64) && !checked_shift_left(1U, 4, v) && (v == 16) &&
           !checked_round_div(5U, 2U, v) && (v == 3) && !checked_ceil_div(4U, 3U, v) && (v == 2) &&
           !checked_sign_extend(15U, 4, s) && (s == -1) && !checked_abs(-5, s) && (s == 5) &&
           !checked_field_insert(0U, 7U, 1, 3, v) && (v == 14) && !checked_offset(3U, 2U, 1U, 8U, v) && (v == 7) &&
           !checked_align_range(7U, 3U, 4U, v, size) && (v == 4) && (size == 8) &&
           cache_line_range(0U, 2U, 3U, v, size) && !cache_line_range(31U, 2U, 32U, v, size) && (v == 0) &&
           (size == 64) && !checked_mul_div_ceil(top - 1, top - 1, top, wide) && (wide == top - 1) &&
           !checked_mul_div_nearest(top - 1, top - 1, top, wide) && (wide == top - 2);
}
static_assert(checked());
/// @brief Check 24-bit signed samples, partial transfers and rejection before writes.
constexpr bool samples()
{
    std::array<std::byte, 3> b{};
    store_i24_le(b, -8388608);
    if (load_i24_le(b) != -8388608)
    {
        return false;
    }
    store_i24_be(b, -1);
    if (load_i24_be(b) != -1)
    {
        return false;
    }
    store_u24_be(b, 0x123456U);
    if (load_u24_be(b) != 0x123456U)
    {
        return false;
    }
    store_u24_le(b, 0x123456U);
    U out = 42;
    return checked_load_le(b, out) && checked_store_be(b, U{1}) && (load_u24_le(b) == 0x123456U) && (out == 42);
}
static_assert(samples());
/// @brief Exercise a six-byte timestamp.
constexpr bool stamp()
{
    std::array<std::byte, 6> data{};
    store_be_n<6>(data, 0x123456789ABCULL);
    if (load_be_n<U, 6>(data) != 0x123456789ABCULL)
    {
        return false;
    }
    store_le_n<6>(data, 0x123456789ABCULL);
    return load_le_n<U, 6>(data) == 0x123456789ABCULL;
}
static_assert(stamp());
/// @brief Verify both byte orders at every standard fixed width.
template<class T>
constexpr bool wire()
{
    std::array<std::byte, sizeof(T)> b{};
    T                                out{};
    constexpr T                      input = static_cast<T>(0x0123456789ABCDEFULL);
    return !checked_store_le(b, input) && !checked_load_le(b, out) && (out == input) && !checked_store_be(b, input) &&
           !checked_load_be(b, out) && (out == input);
}
static_assert(wire<std::uint8_t>() && wire<std::uint16_t>() && wire<std::uint32_t>() && wire<U>());
}  // namespace
/// @brief Validate signed scaling against a wide reference.
int main()
{
    for (int a = -128; a <= 127; ++a)
    {
        for (int b = -128; b <= 127; ++b)
        {
            for (int d : {-128, -3, -1, 1, 2, 127})
            {
                const int expected = std::clamp((a * b) / d, -128, 127);
                if (mul_div_signed(static_cast<std::int8_t>(a), static_cast<std::int8_t>(b),
                                   static_cast<std::int8_t>(d)) != expected)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
