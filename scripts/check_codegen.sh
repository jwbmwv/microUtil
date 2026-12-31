#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 James Baldwin
# SPDX-License-Identifier: Apache-2.0

# Compare optimized Cortex-M4 core operations against equivalent expressions.
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
arm-none-eabi-g++ -std=c++20 -Iinclude -mcpu=cortex-m4 -mthumb -Os -fno-ipa-icf \
    -ffreestanding -fno-rtti -fno-exceptions -x c++ -c -o "$tmp/probe.o" - <<'CPP'
#include <microutil/util.hpp>
extern "C" unsigned field(unsigned v) { return microutil::field_extract(v, 8, 4); }
extern "C" unsigned reference_field(unsigned v) { return (v >> 8) & 15U; }
extern "C" unsigned aligned(unsigned v) { return microutil::align_down(v, 32U); }
extern "C" unsigned reference_aligned(unsigned v) { return v & ~31U; }
CPP
arm-none-eabi-nm -S -t d "$tmp/probe.o" >"$tmp/sizes"
cat "$tmp/sizes"
for name in field aligned; do
    size=$(awk -v symbol="$name" '$4 == symbol {print $2+0}' "$tmp/sizes")
    baseline=$(awk -v symbol="reference_$name" '$4 == symbol {print $2+0}' "$tmp/sizes")
    [[ -n "$size" && -n "$baseline" && "$size" -le "$baseline" ]]
done
if arm-none-eabi-nm -uC "$tmp/probe.o" | grep -E 'operator new|malloc|__cxa_throw|__dynamic_cast'; then
    exit 1
fi
