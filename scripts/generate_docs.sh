#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 James Baldwin
# SPDX-License-Identifier: Apache-2.0

set -euo pipefail
cd "$(dirname "$0")/.."
for tool in "${DOXYGEN:-doxygen}" dot; do
    command -v "$tool" >/dev/null || { echo "Missing $tool. Install Doxygen and Graphviz." >&2; exit 1; }
done

mkdir -p docs/doxygen
log=docs/doxygen/doxygen-warnings.log
index=docs/doxygen/html/index.html
rm -f "$index"
if ! "${DOXYGEN:-doxygen}" Doxyfile 2>"$log"; then
    cat "$log" >&2
    exit 1
fi
[[ -s "$index" ]] || { echo "Doxygen did not produce $index" >&2; exit 1; }
echo "Documentation: $PWD/$index"
