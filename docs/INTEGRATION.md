# Integration guide

## Git layout

Run `git submodule update --init` in a Git checkout. For archives, provide the revisions listed in [SOURCES](SOURCES.md) or use the core-only configuration.

## CMake

`add_subdirectory(microUtil)` exposes `microutil::microutil` as an INTERFACE target. It looks first for existing targets, then local submodule CMake projects, then installed packages. No automatic network downloads. Disable unused backends with the two `MICROUTIL_WITH_*` options. Host tests can run core-only. For non-CMake build systems, add `include/` and the upstream ETL and Kokkos `include/` directories to the compiler's include path.

## Zephyr

The Zephyr module descriptor points to `zephyr/CMakeLists.txt` and `zephyr/Kconfig`. For a west manifest add a project named `microutil` at `modules/lib/microUtil` with a pinned revision. Alternatively set `ZEPHYR_EXTRA_MODULES` to an absolute path. Zephyr Kconfig defaults enable ETL and MDSpan include paths; set them to `n` if those dependencies are not present. Compile C++ sources with C++20 enabled in the application toolchain; Zephyr itself is not modified by microUtil.

## Bare-metal, FreeRTOS, ThreadX

No RTOS glue is needed. Use a C++20 compiler, link `microutil::microutil`, and keep ETL's `etl_profile.h` consistent across translation units. Disable exceptions/RTTI according to your platform policy. MDSpan is non-owning: caller controls lifetime and layout. If no Kokkos dependency is desired, disable MDSpan backend and avoid including its header.

## Verification commands

From the repository root, run `./scripts/check_headers.sh` for isolated
core header compilation. For a Cortex-M4 cross-check use
`CXX=arm-none-eabi-g++ ./scripts/check_headers.sh -mcpu=cortex-m4 -mthumb`.
The script uses freestanding mode with exceptions and RTTI disabled.

From an initialized Zephyr workspace with a compatible SDK, run
`west build --no-sysbuild -b qemu_cortex_m3 /absolute/path/to/microUtil/tests/zephyr`.
The smoke application includes the core umbrella with both optional backends disabled.

The host backend suite tests each enabled adapter independently. If no Kokkos
target or package is available, configure with `-DCMAKE_CXX_STANDARD=23` and
a library providing `__cpp_lib_mdspan >= 202207L` for native MDSpan.

## Installation

From a configured top-level build run `cmake --install build --prefix /path/to/prefix`.
Set `CMAKE_PREFIX_PATH` to that prefix when configuring a consumer. Installed
headers use the same paths as the source tree, such as `<microutil/util.hpp>`.
The package and source tree expose `microutil::core`
for dependency-free C++20 consumers.

```cmake
find_package(microUtil 1.0.0 CONFIG REQUIRED)
target_link_libraries(firmware PRIVATE microutil::core)
```

Installed `microutil::microutil` adds requested package components. Use
`find_package(microUtil CONFIG REQUIRED COMPONENTS ETL MDSpan)` with separately
installed ETL and Kokkos packages. No upstream sources are installed by microUtil.
Native MDSpan consumers can use core with a C++23 standard library exporting
the MDSpan feature macro. For source builds the ETL and MDSpan options still
default to ON. Disable unused adapters if submodules are absent.

In a parent CMake project, add microUtil before the companion libraries.
Use the same dependency configuration across translation units. Never mix Kokkos namespace configurations
across translation units. The adapter honors the namespace selected by the
first upstream header. Prefer the default Kokkos header directly.

Run `scripts/check_package.sh` for the relocated installation and parent
project checks. After building the Zephyr smoke app for `qemu_cortex_m3`,
run `scripts/run_qemu.sh path/to/zephyr.elf`. Success requires the runtime
pass marker. The emulator idles after main returns and is stopped by timeout.
