// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file main.cpp
/// @brief Zephyr runtime integration checks.
#include <microutil/util.hpp>
#include <array>
#include <zephyr/sys/printk.h>

/// @brief Exercise target arithmetic, serialization and narrow argument rejection.
int main()
{
    using namespace microutil;
    volatile std::uint64_t   sample = 0x100000001ULL;
    const std::uint64_t      value  = sample;
    std::size_t              bytes  = 17;
    std::uint64_t            scaled{};
    std::array<std::byte, 3> wire{};
    store_i24_le(wire, -123);
    if (((sizeof(bytes) == 4) && (!checked_size_bytes<unsigned>(value, bytes) || (bytes != 17))) ||
        (bit_mask<unsigned>(value) != 0) || (elapsed_bits<24>(1U, 0xFFFFFFU) != 2U) || (load_i24_le(wire) != -123) ||
        checked_mul_div(value, value, value, scaled) || (scaled != value))
    {
        printk("microUtil runtime FAIL\n");
        return 1;
    }
    printk("microUtil runtime PASS\n");
    return 0;
}
