// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file arithmetic.cpp
/// @brief Exhaustive narrow arithmetic and boundary checks.
#include <microutil/util.hpp>
#include <algorithm>
#include <cstdint>
#include <limits>

namespace
{
/// @brief Check arithmetic against a wider mathematical reference including failure side effects.
template<class T>
bool exhaustive() noexcept
{
    static_assert(sizeof(T) == 1);
    constexpr int low  = std::is_signed_v<T> ? -128 : 0;
    constexpr int high = low + 255;
    for (int i = low; i <= high; ++i)
    {
        for (int j = low; j <= high; ++j)
        {
            const auto a       = static_cast<T>(i);
            const auto b       = static_cast<T>(j);
            const auto matches = [=](auto fn, T saturated, int result)
            {
                T          out      = 42;
                const bool overflow = (result < low) || (result > high);
                return (fn(a, b, out) == overflow) && (out == (overflow ? 42 : result)) &&
                       (saturated == std::clamp(result, low, high));
            };
            using namespace microutil;
            if (!matches(checked_add<T>, add_sat(a, b), i + j) || !matches(checked_sub<T>, sub_sat(a, b), i - j) ||
                !matches(checked_mul<T>, mul_sat(a, b), i * j) ||
                ((j != 0) && (div_sat(a, b) != std::clamp(i / j, low, high))))
            {
                return false;
            }
        }
    }
    return true;
}
/// @brief Exercise integer limits without relying on a wider integer type.
template<class T>
constexpr bool boundaries() noexcept
{
    using namespace microutil;
    constexpr T hi  = std::numeric_limits<T>::max();
    constexpr T lo  = std::numeric_limits<T>::min();
    T           out = 1;
    if (!checked_add(hi, T{1}, out) || !checked_sub(lo, T{1}, out) || !checked_mul(hi, T{2}, out) || (out != 1) ||
        (add_sat(hi, T{1}) != hi) || (sub_sat(lo, T{1}) != lo) || (mul_sat(hi, T{2}) != hi))
    {
        return false;
    }
    if constexpr (std::is_signed_v<T>)
    {
        return checked_mul(lo, T{-1}, out) && (out == 1) && (div_sat(lo, T{-1}) == hi) && (mul_sat(lo, T{-1}) == hi);
    }
    else
    {
        return (shl(hi, std::numeric_limits<int>::min()) == 0) && (shr(hi, 64) == 0) && (bit_repeat(hi, 0) == 0) &&
               (bit_repeat(hi, 65) == 0);
    }
}
static_assert(boundaries<std::int16_t>() && boundaries<std::uint16_t>());
static_assert(boundaries<std::int32_t>() && boundaries<std::uint32_t>());
static_assert(boundaries<std::int64_t>() && boundaries<std::uint64_t>());
}  // namespace
/// @brief Run both exhaustive suites.
int main()
{
    return (exhaustive<std::int8_t>() && exhaustive<std::uint8_t>()) ? 0 : 1;
}
