// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file properties.cpp
/// @brief Boundary and reference arithmetic tests.
#include <microutil/util.hpp>
#include <array>
#include <cstdint>
#include <limits>
namespace
{
using namespace microutil;
using Byte = std::uint8_t;
/// @brief Check argument bounds before conversion to a machine word.
constexpr bool narrowing()
{
    std::size_t out = 17;
    if (!checked_size_bytes<int>(-1, out) || (out != 17))
    {
        return false;
    }
    if constexpr (sizeof(std::size_t) < 8)
    {
        if (!checked_size_bytes<unsigned>(0x100000001ULL, out) || (out != 17))
        {
            return false;
        }
    }
    return (bit_mask<unsigned>(0x100000001ULL) == 0) && (field_insert(3U, 0U, 0x100000001ULL, 1) == 3U);
}
static_assert(narrowing());
/// @brief Compare all eight-bit field locations and values against a wider reference.
bool fields()
{
    for (unsigned x = 0; x < 256; ++x)
    {
        const auto v = static_cast<Byte>(x);
        for (unsigned width = 0; width <= 9; ++width)
        {
            if ((width > 0) && (width <= 8))
            {
                const int  half = 1 << (width - 1);
                const auto raw  = static_cast<int>(x) & ((2 * half) - 1);
                if (sign_extend<std::int16_t>(v, width) != ((raw >= half) ? (raw - 2 * half) : raw))
                {
                    return false;
                }
            }
            for (unsigned pos = 0; pos <= 9; ++pos)
            {
                const unsigned mask = ((pos + width) <= 8) ? (((1U << width) - 1) << pos) : 0;
                if ((field_mask<Byte>(pos, width) != mask) || (field_extract(v, pos, width) != ((x & mask) >> pos)) ||
                    (field_insert(v, Byte{0xA5}, pos, width) != ((x & ~mask) | ((0xA5U << pos) & mask))))
                {
                    return false;
                }
            }
        }
        for (unsigned y = 0; y < 256; ++y)
        {
            const auto     other = static_cast<Byte>(y);
            const unsigned d     = (x + 256 - y) % 256;
            if (counter_after(v, other) != ((d > 0) && (d < 128)))
            {
                return false;
            }
            if (y > 0)
            {
                Byte       result   = 11;
                const auto expected = ((x + y - 1) / y) * y;
                if ((checked_align_up(v, other, result) != (expected > 255)) ||
                    (result != ((expected > 255) ? 11U : expected)))
                {
                    return false;
                }
            }
        }
    }
    return true;
}
/// @brief Cross-check wide scaling against a wider host reference, including unrepresentable quotients.
template<class T, class Wide>
bool scaling()
{
    std::uint64_t state    = 12345;
    auto          generate = [&]()
    {
        state = (state * 6364136223846793005ULL) + 1;
        return static_cast<T>(state >> ((sizeof(state) - sizeof(T)) * 8));
    };
    for (unsigned i = 0; i < 20000; ++i)
    {
        const T    a         = generate();
        const T    b         = generate();
        const T    raw       = generate();
        const T    d         = (raw == 0) ? T{1} : raw;
        const Wide product   = static_cast<Wide>(a) * b;
        const Wide quotient  = product / d;
        const Wide remainder = product % d;
        const auto matches   = [&](rounding_mode mode, Wide expected)
        {
            const bool overflow = expected > std::numeric_limits<T>::max();
            T          out      = 13;
            return (checked_mul_div(a, b, d, out, mode) == overflow) && (out == (overflow ? 13 : expected));
        };
        if (!matches(rounding_mode::toward_zero, quotient) ||
            !matches(rounding_mode::toward_negative_infinity, quotient) ||
            !matches(rounding_mode::toward_positive_infinity, quotient + (remainder != 0)) ||
            !matches(rounding_mode::nearest, quotient + ((remainder * 2) >= d)))
        {
            return false;
        }
    }
    return true;
}
/// @brief Validate all endpoint conversions from one source type.
template<class From, class To>
constexpr bool convert()
{
    for (auto v : {std::numeric_limits<From>::min(), From{0}, From{1}, std::numeric_limits<From>::max()})
    {
        To         result = 1;
        const bool below  = std::cmp_less(v, std::numeric_limits<To>::min());
        const bool above  = std::cmp_greater(v, std::numeric_limits<To>::max());
        if (checked_cast(v, result) != (below || above))
        {
            return false;
        }
        if (result != ((below || above) ? To{1} : static_cast<To>(v)))
        {
            return false;
        }
        const To bounded = above ? std::numeric_limits<To>::max() : static_cast<To>(v);
        if (saturate_cast<To>(v) != (below ? std::numeric_limits<To>::min() : bounded))
        {
            return false;
        }
    }
    return true;
}
/// @brief Exercise the full signed and unsigned fixed-width conversion matrix.
template<class... Types>
constexpr bool conversions()
{
    const auto row = []<class From>() { return (convert<From, Types>() && ...); };
    return (row.template operator()<Types>() && ...);
}
static_assert(conversions<std::int8_t, Byte, std::int16_t, std::uint16_t, std::int32_t, std::uint32_t, std::int64_t,
                          std::uint64_t>());
}  // namespace
/// @brief Run exhaustive and deterministic wide checks.
int main()
{
    if (!fields() || !scaling<std::uint32_t, std::uint64_t>())
    {
        return 1;
    }
#if defined(__SIZEOF_INT128__)
    if (!scaling<std::uint64_t, __uint128_t>())
    {
        return 2;
    }
#endif
    return 0;
}
