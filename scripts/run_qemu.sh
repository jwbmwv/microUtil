#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 James Baldwin
# SPDX-License-Identifier: Apache-2.0

set -euo pipefail
image=${1:-build/zephyr/zephyr/zephyr.elf}
log=$(mktemp)
trap 'rm -f "$log"' EXIT
status=0
timeout 8 qemu-system-arm -M lm3s6965evb -nographic -no-reboot -kernel "$image" >"$log" 2>&1 || status=$?
cat "$log"
# Zephyr idles after main returns.
[[ "$status" == 0 || "$status" == 124 ]]
grep -q 'microUtil runtime PASS' "$log"
! grep -Eq 'runtime FAIL|FATAL ERROR|FAULT' "$log"
