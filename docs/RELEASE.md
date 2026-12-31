# Release procedure

The public version comes from `include/microutil/version.hpp`. Keep the first README
heading, package consumer tests, and companion
minimum versions in sync. Initialize submodules before qualification.
`scripts/check_release.py` checks version limits, tag spelling if supplied,
recorded revisions, local dependency commits and clean submodule trees.

Run the host, sanitizer, native dispatch, architecture, package, documentation
and Zephyr gates described in the [CI workflow](../.github/workflows/ci.yml).
Review [local validation and limitations](VALIDATION.md) and run the
companion suites in both modes after changing a companion integration.

```sh
git submodule update --init
./scripts/check_release.py v1.0.0
./scripts/check_package.sh
./scripts/package_release.sh v1.0.0
(cd build/artifacts && sha256sum -c microUtil-1.0.0.tar.gz.sha256)
```

The archive contains installed headers, CMake metadata, licenses, examples
and documentation. It excludes upstream sources. Extract into a new prefix
and set CMAKE_PREFIX_PATH to the directory containing include and lib.
The script tests the extracted distribution before producing its checksum.

The workflow builds an artifact only after all prerequisite jobs pass. A tag
must match the header exactly, including the leading v. It does not push
commits, create tags or publish GitHub releases. The local packaging script
uses working-tree contents. A public release should use the artifact from
the reviewed tagged commit.
