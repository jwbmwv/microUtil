#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 James Baldwin
# SPDX-License-Identifier: Apache-2.0

"""Validate version declarations and pinned submodule provenance before packaging."""
from pathlib import Path
import re
import subprocess
import sys

root = Path(__file__).resolve().parents[1]


def read(name):
    return (root / name).read_text(encoding="utf-8")


def require(condition, message):
    if not condition:
        raise SystemExit(message)


def git(*args):
    return subprocess.check_output(["git", *args], cwd=root, text=True).strip()


def check():
    parts = []
    for key, limit in (("MAJOR", 65535), ("MINOR", 99), ("PATCH", 99)):
        matches = re.findall(rf"^#define MICROUTIL_VERSION_{key} (0|[1-9][0-9]*)$",
                             read("include/microutil/version.hpp"), re.M)
        require(len(matches) == 1 and int(matches[0]) <= limit, f"Invalid version {key}")
        parts.append(matches[0])
    version = ".".join(parts)
    require(read("README.md").splitlines()[0] == f"# microUtil v{version}", "README version mismatch")
    require(len(sys.argv) == 1 or sys.argv[1:] == [f"v{version}"], f"Expected tag v{version}")
    for dep, label in (("etl", "ETL "), ("mdspan", "Kokkos MDSpan")):
        path = f"external/{dep}"
        entry = git("ls-files", "--stage", "--", path).split()
        require(len(entry) == 4 and entry[0] == "160000", f"Missing gitlink for {path}")
        revision = entry[1]
        require(any(line.startswith("- " + label) and f"`{revision}`" in line
                    for line in read("docs/SOURCES.md").splitlines()), f"Unrecorded {dep} revision")
        require(git("-C", path, "rev-parse", "HEAD") == revision, f"Initialize {path} at {revision}")
        require(not git("-C", path, "status", "--porcelain"), f"Modified dependency {path}")
    print(version)


if __name__ == "__main__":
    check()
