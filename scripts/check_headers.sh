#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 James Baldwin
# SPDX-License-Identifier: Apache-2.0

# Compile each core header as the first and only include.
set -euo pipefail
cd "$(dirname "$0")/.."
for file in include/microutil/*.hpp; do
    case "$file" in include/microutil/etl.hpp|include/microutil/mdspan.hpp) continue ;; esac
    printf '#include <%s>\n' "${file#include/}" |
        "${CXX:-c++}" -std="c++${STANDARD:-20}" -Iinclude -Wall -Wextra -Werror \
        -ffreestanding -fno-exceptions -fno-rtti "$@" -x c++ -fsyntax-only -
done
