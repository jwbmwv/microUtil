#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 James Baldwin
# SPDX-License-Identifier: Apache-2.0

# Compile identical reference tests against libc++ native facilities and C++20 fallbacks.
set -euo pipefail
cd "$(dirname "$0")/.."
out=build/dispatch
mkdir -p "$out"
compiler=${CXX:-clang++}
for std in 20 23 2c; do
    flags=(-std=c++"$std" -stdlib=libc++ -Wall -Wextra -Werror -fno-rtti -fno-exceptions -Iinclude)
    echo "Testing C++$std"
    "$compiler" "${flags[@]}" -x c++ -fsyntax-only - <<'CPP'
#include <microutil/util.hpp>
#if __cplusplus == 202002L
static_assert(!MICROUTIL_STD_SAT);
#if defined(__cpp_lib_byteswap) || defined(__cpp_lib_forward_like) || defined(__cpp_lib_to_underlying)
#error Expected C++20 fallback paths
#endif
#else
#include <microutil/mdspan.hpp>
static_assert(microutil::md::native);
static_assert(__cpp_lib_byteswap >= 202110L);
static_assert(__cpp_lib_to_underlying >= 202102L);
static_assert(__cpp_lib_forward_like >= 202207L);
#if __cplusplus > 202302L
static_assert(MICROUTIL_STD_SAT);
#endif
#endif
CPP
    suites=(arithmetic properties embedded contracts qualification core)
    if [[ "$std" != 20 ]]; then suites+=(backends); fi
    for suite in "${suites[@]}"; do
        "$compiler" "${flags[@]}" -DTEST_ETL=0 -DTEST_MDSPAN=1 "tests/$suite.cpp" -o "$out/$suite-$std"
        "$out/$suite-$std"
    done
done
