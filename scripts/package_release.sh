#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 James Baldwin
# SPDX-License-Identifier: Apache-2.0

# Build and consume a relocatable, timestamp-independent development kit.
set -euo pipefail
cd "$(dirname "$0")/.."
version=$(./scripts/check_release.py "$@")
name="microUtil-$version"
mkdir -p build/artifacts
dest="$PWD/build/artifacts"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cmake -S . -B "$tmp/build" -DCMAKE_INSTALL_LIBDIR=lib -DMICROUTIL_BUILD_TESTS=OFF -DMICROUTIL_WITH_ETL=OFF \
    -DMICROUTIL_WITH_MDSPAN=OFF -DMICROUTIL_INSTALL=ON
cmake --install "$tmp/build" --prefix "$tmp/$name"
doc="$tmp/$name/share/microUtil"
cp README.md "$doc"
mkdir -p "$doc/docs" "$doc/examples"
cp docs/*.md "$doc/docs/"
cp examples/sensor_frame.cpp "$doc/examples/"
tar -C "$tmp" --sort=name --mtime=@0 --owner=0 --group=0 --numeric-owner \
    --mode='u+rwX,go+rX,go-w' -cf - "$name" | gzip -n >"$tmp/$name.tar.gz"
mkdir "$tmp/verify"
tar xzf "$tmp/$name.tar.gz" -C "$tmp/verify"
cmake -S tests/package -B "$tmp/consume" -DCMAKE_PREFIX_PATH="$tmp/verify/$name" \
    -DmicroUtil_DIR="$tmp/verify/$name/lib/cmake/microUtil" -DTEST_MISSING=ON
cmake --build "$tmp/consume"
ctest --test-dir "$tmp/consume" --no-tests=error --output-on-failure
mv "$tmp/$name.tar.gz" "$dest/"
cd "$dest"
sha256sum "$name.tar.gz" > "$name.tar.gz.sha256"
sha256sum -c "$name.tar.gz.sha256"
