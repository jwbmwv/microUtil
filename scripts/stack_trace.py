# SPDX-FileCopyrightText: 2026 James Baldwin
# SPDX-License-Identifier: Apache-2.0

"""Measure the deterministic reset probe's peak stack from QEMU CPU snapshots."""

import re
import sys

top = 0x20010000
minimum = top
blocks = samples = 0
exit_request = False
with open(sys.argv[1], encoding="ascii") as trace:
    for line in trace:
        if line.startswith("Trace "):
            blocks += 1
            exit_request = False
        if line.startswith("R00="):
            exit_request = line.startswith("R00=00000018 R01=00020026 ")
        if line.startswith("R12="):
            sp = int(re.search(r"R13=([0-9a-f]{8}) ", line)[1], 16)
            if blocks != samples + 1 or (samples == 0 and sp != top):
                sys.exit("Invalid reset stack or incomplete instruction trace")
            if not 0x20000010 <= sp <= top or sp % 4:
                sys.exit("Stack outside probe RAM or misaligned")
            samples += 1
            minimum = min(minimum, sp)

if not samples or samples != blocks or not exit_request or minimum == top:
    sys.exit("Missing stack samples or successful semihosting exit")
depth = top - minimum
if depth > 192:
    sys.exit(f"Probe exceeded stack budget with {depth} bytes")
print(samples, depth)
