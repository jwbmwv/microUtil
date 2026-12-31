# microUtil v1.0.0

A **C++20-minimum, header-only** utility layer for microHAL, micrOSAL, microLA and independent embedded applications. It runs without an RTOS, as a CMake subproject, or as a Zephyr module. The core library has no dynamic allocation, RTTI, exception or RTOS dependencies.

## Design

- **Reuse ETL** for embedded containers, `etl::expected`, ranges, `etl::span`, and fixed-capacity callables. Do not copy ETL source into microUtil.
- **Reuse Kokkos MDSpan** for C++20 multidimensional non-owning views. Prefer native `std::mdspan` where available, but note the distinct types and indexing syntax.
- **Provide shared scalar helpers and focused C++23/26/29 utilities** where small, auditable, allocation-free backports make sense: `to_underlying`, `forward_like`, `byteswap`, saturation arithmetic, checked arithmetic, bit permutations and safe unsigned shifts.
- Native dispatch is controlled by **library feature-test macros**, not only `__cplusplus`. Avoid injecting definitions into `namespace std`.
- External dependencies are **Git submodules or preinstalled CMake targets**. No network fetch during configuration.

## Get started

Clone microUtil into your application, then initialize dependencies:

~~~sh
git submodule update --init --recursive
cmake -S . -B build -DCMAKE_CXX_STANDARD=20
cmake --build build
ctest --test-dir build --output-on-failure
~~~

The Git submodules pin the tested revisions listed in [SOURCES](docs/SOURCES.md).
For source archives, supply those dependencies separately or disable the backends.

For a core-only host build without upstream dependencies:

~~~sh
cmake -S . -B build -DMICROUTIL_WITH_ETL=OFF -DMICROUTIL_WITH_MDSPAN=OFF
cmake --build build && ctest --test-dir build --output-on-failure
~~~

### CMake subproject for other RTOSes

~~~cmake
add_subdirectory(third_party/microUtil)
target_link_libraries(my_firmware PRIVATE microutil::microutil)
~~~

If a parent already defines `etl::etl` and `mdspan::mdspan`, microUtil uses those targets. Set `MICROUTIL_WITH_ETL` or `MICROUTIL_WITH_MDSPAN` to OFF for configurations that do not use them. For a dependency-free target, use `microutil::core`. See [installation and package components](docs/INTEGRATION.md#installation).

### Zephyr module

`zephyr/module.yml`, `zephyr/Kconfig`, and `zephyr/CMakeLists.txt` provide out-of-tree module discovery. Place microUtil in your west workspace and add it to the west manifest, or set `ZEPHYR_EXTRA_MODULES` to the module directory before `find_package(Zephyr ...)`. Enable `CONFIG_MICROUTIL=y`. The default ETL and Kokkos options require initialized submodules. For core-only firmware use `CONFIG_MICROUTIL_ETL=n` and `CONFIG_MICROUTIL_MDSPAN=n`.

Zephyr owns the compiler flags and runtime. microUtil only adds include paths, never calls kernel APIs or creates threads. It is usable with FreeRTOS, ThreadX, bare-metal, or vendor SDKs through ordinary CMake.

## Public headers

| Header | Purpose | External dependency |
|---|---|---|
| `<microutil/util.hpp>` | Core numeric/bit utilities | None |
| `<microutil/crc.hpp>` | [Streaming and one-shot CRCs](docs/API.md#crc-checksums) | None |
| `<microutil/bit_field.hpp>` | Masks, field updates, bit predicates and sign extension | Standard C++20 |
| `<microutil/alignment.hpp>`, `<microutil/range.hpp>` | Storage sizing, alignment and bounded ranges | Standard C++20 |
| `<microutil/conversion.hpp>` | Checked and saturating integer conversion | Standard C++20 |
| `<microutil/endian.hpp>` | Fixed-extent byte loads, stores and 24-bit samples | Eight-bit bytes |
| `<microutil/counter.hpp>` | Wrapping ticks and ring indices | Standard C++20 |
| `<microutil/scaling.hpp>` | Integer rounding, roots and rational scaling | Standard C++20 |
| `<microutil/timing.hpp>`, `<microutil/counter.hpp>` | Tick and period conversion, ppm, programmable timers, counter extension | Standard C++20 |
| `<microutil/boundary.hpp>` | Cache-line expansion, page calculations, containment | Standard C++20 |
| `<microutil/checked_ops.hpp>` | Checked reductions, shifts, fields, offsets, rounding | Standard C++20 |
| `<microutil/integer.hpp>`, `<microutil/type_utils.hpp>` | Signed scaling, bit counts, enum and type queries | Standard C++20 |
| `<microutil/numeric.hpp>` | `ceil_div`, `next_index`, `range_fits`, `sign`, `unsigned_abs`, `abs_diff` | Standard C++20 |
| `<microutil/version.hpp>` | `microutil::version()` and `MICROUTIL_VERSION_*` macros, also included by `microutil/util.hpp` | Standard C++20 |
| `<microutil/utility.hpp>` | `to_underlying`, `forward_like` | Standard C++20 |
| `<microutil/bit.hpp>` | `byteswap`, `bit_reverse`, `bit_repeat`, `bit_compress`, `bit_expand`, `shl`, `shr` | Standard C++20 |
| `<microutil/saturation.hpp>` | `add_sat`, `sub_sat`, `mul_sat`, `div_sat` | Standard C++20 |
| `<microutil/checked.hpp>` | `checked_add`, `checked_sub`, `checked_mul`, `checked_div`, `checked_negate`, `checked_mul_add` | Standard C++20 |
| `<microutil/etl.hpp>` | ETL storage selection and convenience aliases; native ETL APIs remain in `etl::` | ETL |
| `<microutil/mdspan.hpp>` | `microutil::md` namespace for native or Kokkos MDSpan | Kokkos when native unavailable |

## Guarantees and caveats

- No dynamic memory allocation in microUtil's own functions; **do not assume all native standard-library or third-party operations are allocation-free**. ETL provides fixed-capacity alternatives.
- `byteswap` fallback requires 8-bit bytes and unique object representations; standard native dispatch is used when available.
- Bit permutation functions operate on built-in unsigned integer types; bit width is `numeric_limits<T>::digits`.
- `bit_repeat(x,length)` repeats the low `length` bits; invalid lengths return zero (microUtil extension; draft C++29 behavior may differ).
- `shl`/`shr` currently accept unsigned values and integral shift counts; negative counts reverse direction; overlong shifts return zero. **Signed values are not supported yet**.
- Saturation operations use mathematical saturation and avoid signed overflow. `div_sat` requires nonzero divisor.
- `checked_*` return `true` on failure and leave the output untouched; this is intentionally **not** the exact C++26 `std::ckd_*` API.
- `etl::expected` and `std::expected` are not interchangeable types. The `embedded_expected` alias always means ETL.
- Native `std::mdspan` and Kokkos MDSpan are not ABI-identical; C++20 Kokkos commonly uses `operator()` while native C++23 uses multidimensional `operator[]`. Do not export backend-dependent types across stable binary boundaries.
- Draft C++29 dispatch uses `__cpp_lib_bitops >= 202606L` for shifts and `>= 202607L` for permutations. Earlier libraries use the C++20 implementations.

## Integration with companion libraries

- **microHAL:** use bit operations for register fields and endianness, ETL for bounded queues, and checked arithmetic for buffer lengths. Preserve `volatile` semantics; do not treat register addresses as ordinary mdspan memory.
- **micrOSAL:** ETL bounded queues/callables may be useful; OS abstractions remain in micrOSAL. No Zephyr types in microUtil's public headers.
- **microLA:** Kokkos MDSpan can describe matrices and slices without ownership. Keep mathematical algorithms in microLA and document row/column-major layouts.
- **Other libraries:** depend on microUtil.

## Testing and release gate

Host core tests are self-contained and cover constexpr checks and exhaustive 8-bit compress/expand round-trips. Backend tests require real ETL and Kokkos headers. Required before a production tag: GCC/Clang/MSVC plus IAR/ARM embedded compiler matrix; C++20 and C++23; `-fno-exceptions -fno-rtti` where supported; static analysis; ASan/UBSan on host; cross-compile Zephyr and a non-Zephyr RTOS; signed/unsigned edge cases; size/performance benchmarks. See the [integration guide](docs/INTEGRATION.md) for the Zephyr smoke build.

See [Architecture](docs/ARCHITECTURE.md), [Integration](docs/INTEGRATION.md), [API and tests](docs/API.md), [Graphify](docs/GRAPHIFY.md), and [AGENTS.md](AGENTS.md).

## Formatting and static analysis

Run `./scripts/format.sh` to format the headers and tests. CI uses Clang 18
and checks formatting without editing files. With both dependencies available,
run the same checks locally from the repository root.

```sh
./scripts/format.sh --check
cmake -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_CXX_STANDARD=20 -DMICROUTIL_BUILD_TESTS=ON
BUILD_DIR=build ./scripts/tidy.sh --warnings-as-errors='*'
```

Repeat with C++23 for the second CI configuration. The test translation units
include the library headers. Set `TIDY_INCLUDE_REGEX` to select test files,
`TIDY_JOBS` to limit parallelism, or `CLANG_FORMAT` and `CLANG_TIDY` to select
executables. The tidy script requires Python 3.9 or later.

## API documentation

Install Doxygen and Graphviz (on Ubuntu, `sudo apt install doxygen graphviz`).
Run `./scripts/generate_docs.sh` and open `docs/doxygen/html/index.html`.
Set `DOXYGEN` to select another executable. CI also builds the HTML and
uploads it as the `microUtil-api` artifact.

See the [API contract](docs/API.md) and [integration guide](docs/INTEGRATION.md).

## License

First-party code is licensed exclusively under the [Apache License 2.0](LICENSE).
See [NOTICE](NOTICE) for attribution and [AI_DISCLOSURE.md](AI_DISCLOSURE.md)
for information about AI-assisted development.
See also [dependency licenses](docs/SOURCES.md).

See [validation and qualification limits](docs/VALIDATION.md).

## Example

The [sensor frame example](examples/sensor_frame.cpp) shows how to decode a
signed sensor reading and measure time across rollover. See the
[qualification and release procedure](docs/RELEASE.md).
