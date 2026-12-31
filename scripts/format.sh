#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 James Baldwin
# SPDX-License-Identifier: Apache-2.0

set -euo pipefail
cd "$(dirname "$0")/.."

case "${1:-}" in
    "") options=(-i) ;;
    --check) options=(--dry-run --Werror) ;;
    -h|--help) echo "Usage: ./scripts/format.sh [--check]"; exit 0 ;;
    *) echo "Usage: ./scripts/format.sh [--check]" >&2; exit 2 ;;
esac

mapfile -d '' files < <(find include tests examples benchmarks -type f \( -name '*.hpp' -o -name '*.cpp' -o -name '*.h' -o -name '*.c' -o -name '*.inl' \) -print0 | sort -z)
(( ${#files[@]} > 0 )) || exit 1
echo "clang-format: ${#files[@]} files"
"${CLANG_FORMAT:-clang-format-18}" --style=file "${options[@]}" "${files[@]}"
