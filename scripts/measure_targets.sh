#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 James Baldwin
# SPDX-License-Identifier: Apache-2.0

set -euo pipefail
cd "$(dirname "$0")/.."
out=${1:-build/metrics}
mkdir -p "$out"
echo "cpu flash_bytes static_ram_bytes largest_frame_bytes instructions peak_stack_bytes"
for cpu in cortex-m0plus cortex-m3 cortex-m4 cortex-m7 cortex-m33; do
    flags=(-mcpu="$cpu" -mthumb -mfloat-abi=soft)
    obj="$out/$cpu"
    arm-none-eabi-g++ "${flags[@]}" -Iinclude -std=c++20 -Os -ffreestanding -fno-exceptions \
        -fno-rtti -fstack-usage -c benchmarks/probe.cpp -o "$obj.o"
    arm-none-eabi-g++ "${flags[@]}" -nostdlib -T benchmarks/probe.ld "$obj.o" -lgcc -o "$obj.elf"
    arm-none-eabi-nm -CS "$obj.elf" >"$obj.symbols"
    if grep -Eq 'operator new|malloc|__cxa_throw|__dynamic_cast|_GLOBAL__sub_I' "$obj.symbols"; then exit 1; fi
    read -r flash ram < <(arm-none-eabi-size "$obj.elf" | awk 'NR==2 {print $1+$2, $2+$3}')
    frame=$(awk -F '\t' 'BEGIN {m=0} $2>m {m=$2+0} END {print m}' "$obj.su")
    # QEMU models the Armv6-M instruction set with Cortex-M0.
    model=${cpu/cortex-m0plus/cortex-m0}
    timeout 10 qemu-system-arm -M lm3s6965evb -cpu "$model" -nographic \
        -semihosting-config enable=on,target=native -accel tcg,one-insn-per-tb=on \
        -d cpu,exec,nochain -D "$obj.trace" -kernel "$obj.elf" 2>"$obj.log"
    metrics=$(python3 scripts/stack_trace.py "$obj.trace")
    echo "$cpu $flash $ram $frame $metrics"
done
