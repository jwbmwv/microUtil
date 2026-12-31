// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file qualification.cpp
/// @brief Constraint checks and independent arithmetic oracles.
#include <microutil/util.hpp>
#include <algorithm>
#include <cstdint>
#include <limits>
#include <type_traits>
namespace
{
using namespace microutil;
template<class T>
concept can_shift = requires(T value) { microutil::shl(value, 1); };
template<class T>
concept can_count = requires(T value) { elapsed(value, value); };
template<class T>
concept can_saturate = requires(T value) { microutil::mul_sat(value, value); };
template<class T>
concept can_swap = requires(T value) { microutil::byteswap(value); };
template<class T>
concept can_extend = requires(T value) { extend_counter<24>(std::uint64_t{}, value); };
template<class T>
concept can_size = requires(T value, std::size_t& out) { checked_size_bytes<int>(value, out); };
template<class T>
concept can_narrow = requires(T value, int& out) { checked_cast(value, out); };
static_assert(can_shift<unsigned> && !can_shift<int> && !can_shift<bool> && !can_shift<float>);
static_assert(!can_count<int> && !can_count<bool> && can_count<unsigned>);
static_assert(!can_saturate<char> && !can_saturate<bool> && can_saturate<signed char>);
static_assert(!can_swap<bool> && !can_swap<double> && can_swap<int>);
static_assert(!can_extend<std::uint16_t> && can_extend<std::uint32_t>);
static_assert(can_size<int> && !can_size<bool> && !can_size<float>);
static_assert(!can_narrow<bool> && !can_narrow<char> && can_narrow<unsigned>);
static_assert(
    std::is_same_v<decltype(microutil::forward_like<const int&>(std::declval<volatile int&>())), const volatile int&>);
static_assert(std::is_same_v<decltype(microutil::forward_like<int>(std::declval<const int&>())), const int&&>);
/// @brief Independently compute checked and saturated results using twice the input width.
template<class T, class Wide>
bool arithmetic()
{
    constexpr Wide lo     = std::numeric_limits<T>::min();
    constexpr Wide hi     = std::numeric_limits<T>::max();
    std::uint64_t  state  = 0x123456789ABCDEF0ULL;
    auto           sample = [&]()
    {
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        return static_cast<T>(state);
    };
    for (unsigned i = 0; i < 30000; ++i)
    {
        const T    a     = sample();
        const T    b     = sample();
        const Wide x     = a;
        const Wide y     = b;
        const auto check = [&](auto fn, T actual, Wide reference, bool underflow = false)
        {
            const auto bounded = std::clamp(reference, lo, hi);
            const bool invalid = underflow || (bounded != reference);
            T          out     = a;
            const bool failed  = fn(out, b, out);
            return (failed == invalid) && (out == (invalid ? x : reference)) && (actual == (underflow ? lo : bounded));
        };
        if (!check(checked_add<T>, microutil::add_sat(a, b), x + y) ||
            !check(checked_sub<T>, microutil::sub_sat(a, b), x - y, (lo == 0) && (x < y)) ||
            !check(checked_mul<T>, microutil::mul_sat(a, b), x * y) ||
            ((b != 0) && !check(checked_div<T>, microutil::div_sat(a, b), x / y)))
        {
            return false;
        }
    }
    return true;
}
/// @brief Check circular distances and programmable rollover for every valid eight-bit timer state.
bool counters()
{
    for (unsigned period = 1; period < 256; ++period)
    {
        for (unsigned before = 0; before < period; ++before)
        {
            for (unsigned after = 0; after < period; ++after)
            {
                const auto p     = static_cast<std::uint8_t>(period);
                const auto a     = static_cast<std::uint8_t>(before);
                const auto b     = static_cast<std::uint8_t>(after);
                const auto delta = static_cast<std::uint8_t>((after + period - before) % period);
                if ((elapsed_modulo(b, a, p) != delta) || (elapsed_down(a, b, p) != delta) ||
                    (advance_index(a, delta, p) != b))
                {
                    return false;
                }
            }
        }
    }
    return true;
}
}  // namespace
/// @brief Return a distinct failure code for each reference suite.
int main()
{
    if (!arithmetic<std::int16_t, std::int32_t>() || !arithmetic<std::int32_t, std::int64_t>() ||
        !arithmetic<std::uint16_t, std::int64_t>() || !arithmetic<std::uint32_t, std::uint64_t>())
    {
        return 1;
    }
#if defined(__SIZEOF_INT128__)
    if (!arithmetic<std::int64_t, __int128_t>() || !arithmetic<std::uint64_t, __uint128_t>())
    {
        return 2;
    }
#endif
    return counters() ? 0 : 3;
}
