# Validation

These measurements characterize the indicated tools and configurations.
See the release procedure for reproducible qualification commands.

| Configuration | Local result |
|---|---|
| GCC 13 C++20 and C++23, no RTTI or exceptions | 10/10 tests per configuration, including CRC. Clang 18 static analysis |
| Clang 18 C++23, ASan and UBSan (before the CRC suite) | 7 core tests, 8 with ETL, 9 with MDSpan, 9 with both |
| 32-bit GCC core (before the CRC suite) | 7/7 tests including pre-conversion count checks |
| CMake package | Relocated installation, parent project, and installed ETL and Kokkos components passed |
| Arm GNU 13.2 target | Flash bytes | Static RAM bytes | Largest GCC frame bytes | Instructions | Peak stack bytes |
|---|---:|---:|---:|---:|---:|
| Cortex-M0+ | 1188 | 16 | 88 | 5050 | 160 |
| Cortex-M3 | 1220 | 16 | 64 | 3129 | 112 |
| Cortex-M4 | 1228 | 16 | 64 | 3129 | 112 |
| Cortex-M7 | 1228 | 16 | 64 | 3129 | 112 |
| Cortex-M33 | 1296 | 16 | 64 | 3129 | 116 |

Flash includes vectors and arithmetic helpers. Static RAM includes the
probe variables. QEMU uses the lm3s6965evb memory map with the indicated
CPU, substituting its Armv6-M M0 model for the M0+ image. The script
samples R13 before every instruction from reset through successful
semihosted exit and subtracts the minimum from 0x20010000. CI rejects
peaks above 192 bytes, a probe regression budget with 32 bytes of margin.

For these deterministic images the trace reaches the deepest linked call
chain. Inspection with `arm-none-eabi-objdump -d` gives the following
simultaneous allocations in bytes, including the harness and libgcc.

- M0+ reaches 88 (reset) + 16 (__aeabi_uldivmod) + 48 (__udivmoddi4)
  + 8 (__clzdi2). The leaf __clzsi2 adds zero.
- M3, M4 and M7 reach 64 + 16 + 32 in the first three functions.
- M33 reaches 64 + 16 + 36 in those functions.

These maxima apply to the linked probe with the specified operands.
Recheck after changing flags, compiler, runtime or caller. Interrupts,
RTOS context saves and other application call paths require separate budgets.

## Standard-library coverage

Clang 18 and libc++ 20.1.2 passed `scripts/check_dispatch.sh` in C++20,
C++23 and C++26 draft modes. The checks require native byteswap,
forward_like, to_underlying and MDSpan in C++23, and native saturation
arithmetic in C++26 draft mode. The same arithmetic reference tests run
against C++20 fallback implementations. The test suite includes randomized
checked and saturating operations, all four rounding policies and exhaustive
eight-bit programmable timer distances.

## Qualification limits

Physical board execution, hardware cycle and application-wide stack measurements,
MSVC, IAR, native C++29 shifts and permutations and hosted Actions remain unverified.
