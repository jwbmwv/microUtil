# Architecture and dependency boundaries

microUtil has three independent surfaces:

1. **Core** (`include/microutil/util.hpp` and its local includes): pure C++20, constexpr, header-only, no RTOS.
2. **ETL adapter** (`microutil/etl.hpp`): ETL owns expected, containers, spans, ranges and fixed-capacity function wrappers. microUtil does not emulate their full APIs.
3. **MDSpan adapter** (`microutil/mdspan.hpp`): native standard library when feature-tested; otherwise Kokkos. Keep the implementation choice visible via `microutil::md::native`.

Dependency direction: microHAL/micrOSAL/microLA -> microUtil -> ETL/Kokkos. microUtil must never depend on companion libraries. Zephyr is build integration only, not a runtime dependency.

## Configuration and feature dispatch

CMake options: `MICROUTIL_WITH_ETL`, `MICROUTIL_WITH_MDSPAN`, `MICROUTIL_BUILD_TESTS`, `MICROUTIL_INSTALL`. Zephyr options: `CONFIG_MICROUTIL`, `CONFIG_MICROUTIL_ETL`, `CONFIG_MICROUTIL_MDSPAN`. Feature-test macros are read from `<version>` and appropriate standard headers. Never force a native implementation based only on GCC/MSVC/Clang version.

## Compatibility policy

Semantic compatibility is distinct from type identity. Keep ETL types named ETL. Avoid conditional aliases that change public type identity or ABI when switching language mode. Core functions have stable signatures across language modes, but C++29 proposed APIs may evolve before final standardization. Public API changes require tests.

## Resource constraints

No heap, RTTI, exceptions or threads in core. Scalar operations are bounded by integer width. Checked span reductions are linear in the supplied length. Backend policies are the consumer's responsibility: verify ETL profile, Kokkos layout and allocator behavior. No global constructors, hidden state or OS calls.

## Release readiness

See [validation results](VALIDATION.md) for toolchains, test coverage and outstanding release checks.
