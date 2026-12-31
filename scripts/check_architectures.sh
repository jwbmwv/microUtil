#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 James Baldwin
# SPDX-License-Identifier: Apache-2.0

set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build/targets
check_target() {
    local name=$1 compiler=$2
    shift 2
    echo "Checking $name using $compiler"
    CXX="$compiler" scripts/check_headers.sh "$@"
    for suite in arithmetic contracts embedded properties qualification; do
        "$compiler" "$@" -std=c++20 -Iinclude -ffreestanding -fno-exceptions -fno-rtti -Os \
            -Wall -Wextra -Werror -c "tests/$suite.cpp" -o "build/targets/$name-$suite.o"
    done
}
if [[ ${1:-all} != riscv ]]; then
    for cpu in cortex-m0plus cortex-m3 cortex-m4 cortex-m7 cortex-m33; do
        check_target "$cpu" arm-none-eabi-g++ -mcpu="$cpu" -mthumb -mfloat-abi=soft
    done
fi
if [[ ${1:-all} != arm ]]; then
    check_target rv32imac "${RISCV_CXX:-riscv64-unknown-elf-g++}" -march=rv32imac -mabi=ilp32
    check_target rv64imac "${RISCV_CXX:-riscv64-unknown-elf-g++}" -march=rv64imac -mabi=lp64
fi
