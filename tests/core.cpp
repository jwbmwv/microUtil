// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file core.cpp
/// @brief Compile-time and exhaustive core tests.

#include <microutil/util.hpp>
#include <cstdint>
#include <limits>
#include <string_view>
using namespace microutil;
enum class Sample : unsigned
{
    value = 7
};
static_assert(microutil::to_underlying(Sample::value) == 7U);
static_assert(
    std::is_same_v<decltype(microutil::forward_like<const int>(std::declval<volatile int&>())), const volatile int&&>);
static_assert(std::is_same_v<decltype(microutil::forward_like<int&>(std::declval<const int&>())), const int&>);
static_assert(std::is_same_v<decltype(forward_like<int>(std::declval<int&>())), int&&>);
static_assert(std::is_same_v<decltype(forward_like<const int&>(std::declval<int&>())), const int&>);
static_assert(version().number() == MICROUTIL_VERSION_NUMBER);
static_assert(semantic_version{2, 1, 0}.number() == 20100U);
static_assert(semantic_version{1, 100, 0} < semantic_version{2, 0, 0});
static_assert(semantic_version{2, 99, 99}.number() == 29999U);
static_assert(version_info{1, 2, 3}.number() == 10203);
static_assert(version_info{}.number() == 0);
#ifdef MICROUTIL_TEST_VERSION
static_assert(std::string_view(version_info::string()) == MICROUTIL_TEST_VERSION);
#endif
static_assert(byteswap(std::uint32_t{0x12345678}) == 0x78563412U);
static_assert(bit_reverse(std::uint8_t{0x80}) == 1);
static_assert(bit_repeat(std::uint8_t{2}, 2) == 0xaa);
static_assert(bit_compress(std::uint8_t{0xb0}, std::uint8_t{0xf0}) == 0xb);
static_assert(bit_expand(std::uint8_t{0xb}, std::uint8_t{0xf0}) == 0xb0);
static_assert((MICROUTIL_STD_SHIFT != 0) == (__cpp_lib_bitops >= 202606L));
static_assert((MICROUTIL_STD_BIT_PERM != 0) == (__cpp_lib_bitops >= 202607L));
static_assert(bit_repeat(std::uint8_t{5}, 3) == 0x6d);
static_assert(shl(1U, char16_t{3}) == 8U);
static_assert(shr(8U, char32_t{2}) == 2U);
static_assert(shl(8U, -2) == 2U);
static_assert(shr(8U, std::numeric_limits<long long>::min()) == 0U);
static_assert(shl(1U, std::numeric_limits<unsigned long long>::max()) == 0U);
static_assert(shl(std::uint8_t{1}, 8) == 0);
static_assert(shr(std::uint8_t{8}, -1) == 16);
static_assert(add_sat<std::int8_t>(120, 20) == 127);
static_assert(mul_sat<std::int8_t>(-100, -3) == 127);
template<class T>
concept has_ceil_div = requires(T x) { microutil::ceil_div(x, x); };
static_assert(!has_ceil_div<int> && !has_ceil_div<bool>);
constexpr auto max_count = std::numeric_limits<std::uint64_t>::max();
static_assert(ceil_div(max_count, std::uint64_t{2}) == max_count / 2 + 1);
static_assert(ceil_div(0U, 1U) == 0U);
static_assert(next_index(0U, 1U) == 0U);
static_assert(next_index(1U, 3U) == 2U && next_index(2U, 3U) == 0U);
static_assert(range_fits(max_count, std::uint64_t{1}));
static_assert(!range_fits(max_count, std::uint64_t{2}));
static_assert(!range_fits(0U, 0U));
static_assert(microutil::sign(std::numeric_limits<int>::min()) == -1);
static_assert(microutil::sign(-0.0) == 0 && microutil::sign(42U) == 1U);
static_assert(microutil::sign(std::numeric_limits<double>::quiet_NaN()) == 0);

/// @brief Run the host checks.
/// @return Zero on success, otherwise a failing check identifier.
int main()
{
    for (unsigned x = 0; x < 256; ++x)
    {
        for (unsigned m = 0; m < 256; ++m)
        {
            auto a = static_cast<std::uint8_t>(x);
            auto b = static_cast<std::uint8_t>(m);
            if (range_fits(a, b) != (m != 0 && x + m <= 256) || (m != 0 && ceil_div(a, b) != (x + m - 1) / m) ||
                (x < m && next_index(a, b) != (x + 1) % m))
            {
                return 2;
            }
            if (bit_expand(bit_compress(a, b), b) != (a & b))
            {
                return 1;
            }
        }
    }
    return 0;
}
