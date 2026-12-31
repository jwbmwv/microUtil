// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file probe.cpp
/// @brief Freestanding Cortex-M workload with a checked result.
#include <microutil/util.hpp>
#include <cstdint>

asm(".section .vectors,\"a\"\n.word 0x20010000\n.word reset\n.text");
namespace
{
volatile std::uint64_t input;
volatile std::uint64_t output;
}  // namespace
/// @brief Execute a 64-bit multiply/divide whose product needs more than 64 bits.
extern "C" [[noreturn]] void reset() noexcept
{
    input                 = 0x100000001ULL;
    const std::uint64_t a = input;
    const std::uint64_t b = input;
    const std::uint64_t d = input;
    output                = microutil::mul_div(a, b, d);
    const unsigned reason = (output == 0x100000001ULL) ? 0x20026U : 0x20023U;
    asm volatile("mov r1, %0\nmovs r0, #24\nbkpt #0xab" : : "r"(reason) : "r0", "r1", "memory");
    __builtin_unreachable();
}
