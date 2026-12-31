#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 James Baldwin
# SPDX-License-Identifier: Apache-2.0

set -euo pipefail
cd "$(dirname "$0")/.."
export BUILD_DIR="${BUILD_DIR:-build}"
export CLANG_TIDY="${CLANG_TIDY:-clang-tidy-18}"
export TIDY_JOBS="${TIDY_JOBS:-$(nproc)}"

# The test translation units instantiate the header-only library.
python3 - "$@" <<'PY'
import concurrent.futures
import json
import os
from pathlib import Path
import re
import subprocess
import sys

build = Path(os.environ["BUILD_DIR"])
database = build / "compile_commands.json"
if not database.exists():
    sys.exit("Configure CMake with -DCMAKE_EXPORT_COMPILE_COMMANDS=ON first")
pattern = re.compile(os.getenv("TIDY_INCLUDE_REGEX", ""))
files = set()
for entry in json.loads(database.read_text()):
    source = (Path(entry["directory"]) / entry["file"]).resolve()
    if any(source.is_relative_to(Path.cwd() / folder) for folder in ("tests", "examples")) and pattern.search(str(source)):
        files.add(source)
if not files:
    sys.exit("No microUtil test translation units matched")
jobs = int(os.environ["TIDY_JOBS"])
if jobs < 1:
    sys.exit("TIDY_JOBS must be positive")

def check(source):
    command = [os.environ["CLANG_TIDY"], "-p", str(build), str(source), *sys.argv[1:]]
    return subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)

failed = False
with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
    for source, result in zip(sorted(files), pool.map(check, sorted(files))):
        print(source, result.stdout, sep="\n")
        failed |= result.returncode != 0
sys.exit(failed)
PY
