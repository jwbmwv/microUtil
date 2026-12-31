#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 James Baldwin
# SPDX-License-Identifier: Apache-2.0

set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
mkdir "$tmp/src"
cp -r include cmake CMakeLists.txt LICENSE NOTICE "$tmp/src/"
opts=(-DMICROUTIL_WITH_ETL=OFF -DMICROUTIL_WITH_MDSPAN=OFF)
cmake -S "$tmp/src" -B "$tmp/project" "${opts[@]}" -DMICROUTIL_BUILD_TESTS=OFF
cmake --install "$tmp/project" --prefix "$tmp/original"
mv "$tmp/original" "$tmp/relocated"
cmake -S tests/package -B "$tmp/installed" -DCMAKE_PREFIX_PATH="$tmp/relocated"
cmake -S tests/package -B "$tmp/parent" "${opts[@]}" -DMICROUTIL_SOURCE="$tmp/src"
cmake -S tests/package -B "$tmp/missing" -DCMAKE_PREFIX_PATH="$tmp/relocated" -DTEST_MISSING=ON
for mode in installed parent missing; do
    cmake --build "$tmp/$mode"
    ctest --test-dir "$tmp/$mode" --output-on-failure --no-tests=error
done
if [[ -f external/etl/CMakeLists.txt && -f external/mdspan/CMakeLists.txt ]]; then
    for dep in etl mdspan; do
        cmake -S "external/$dep" -B "$tmp/$dep" -DCMAKE_INSTALL_PREFIX="$tmp/deps"
        cmake --install "$tmp/$dep" >"$tmp/$dep.log"
    done
    cmake -S tests/package -B "$tmp/adapters" -DTEST_INSTALLED_BACKENDS=ON \
        -DCMAKE_PREFIX_PATH="$tmp/relocated;$tmp/deps"
    cmake --build "$tmp/adapters"
    ctest --test-dir "$tmp/adapters" --output-on-failure --no-tests=error
fi
