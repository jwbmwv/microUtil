# AGENTS.md: microUtil development contract

## Mission

Maintain a portable, deterministic C++20 utility library that exposes focused C++23/26/29 additions while reusing ETL and Kokkos MDSpan. microUtil supports Zephyr modules, CMake Git submodules, other RTOSes and bare metal. It is a dependency of microHAL, micrOSAL and microLA, never the reverse.

## Non-negotiable constraints

- C++20 minimum; prefer `constexpr`, `noexcept`, concepts, explicit types and compile-time checks.
- Core must not allocate dynamically, throw, use RTTI, invoke OS services, or rely on global initialization.
- Never put backports in `std` or invent a complete replacement for ETL/Kokkos functionality.
- Native dispatch requires `__cpp_lib_*` checks; compiler version alone is insufficient.
- Keep backend type identity explicit. ETL expected != std expected; Kokkos MDSpan != std mdspan.
- All new public APIs require docs, tests, edge cases and an entry in the API contract.
- Never silently change bit semantics, overflow behavior, integer constraints, ABI or dependency defaults.
- Respect licenses; do not vendor upstream sources without approval and license tracking.

- Every function Doxygen block must document each named argument with an
  `@param` entry using the name from the declaration. Describe what the
  caller passes and any applicable units, valid ranges, or lifetime
  requirements. Use `@param[in]`, `@param[out]`, or `@param[in,out]` where
  direction matters. Document template parameters separately with `@tparam`.

## Repository map

- `include/`: core and explicit backend headers.
- `tests/`: host core and backend integration tests.
- `zephyr/`: Zephyr build metadata and Kconfig; no kernel dependency in core.
- `external/`: pinned ETL and Kokkos submodules, not copied code.
- `docs/`: architecture, integration, API contract, Graphify workflow.

## Before editing

1. Read README, architecture and API contract.
2. Identify the owning layer: core, ETL or Kokkos. Prefer native/upstream implementation.
3. Check toolchain feature-test macros and freestanding limitations.
4. Use Graphify for dependency/impact queries when installed; verify graph evidence against source. Graphify is optional, never required for builds.
5. Confirm the change does not introduce a dependency cycle with companion libraries.

## Verification

- Build and run C++20 and C++23 host tests with warnings-as-errors.
- Test both native and fallback branches where toolchains allow.
- Add compile-time tests and boundary/property tests for bit operations and arithmetic.
- For backend changes, initialize submodules and run real ETL/Kokkos tests; never replace them with mocks and claim validation.
- For Zephyr changes, run a real west build on a representative board; for RTOS-neutral changes also build a non-Zephyr target.
- Run sanitizers/static analysis where supported and compare MCU code size/performance.
- Report untested configurations explicitly.

## PR checklist

- [ ] C++20 compatibility and no unexpected allocations/exceptions/RTTI
- [ ] No duplicate ETL/Kokkos implementation
- [ ] Native dispatch and fallback behavior tested
- [ ] API docs and AGENTS guidance updated as needed
- [ ] Zephyr/CMake integration checked if affected
- [ ] Upstream versions and licenses recorded
- [ ] No generated Graphify output or build artifacts committed

## Known limitations

C++29 shifting and bit proposals are evolving; signed shifts are not implemented. The ZIP contains `.gitmodules` metadata, not upstream gitlinks. ETL/Kokkos and Zephyr builds must be validated after dependency initialization. Never describe the current integration as production-qualified.

## Licensing

- License all first-party code exclusively under Apache-2.0. Start source,
  build and script files with the SPDX file copyright and license lines
  used in this repository, after a shebang where present.
- Use the actual copyright holder and year. Keep existing attributions.
  Do not repeat copyright, author or licensing text in Doxygen blocks.
- Keep the official Apache text in `LICENSE` and `LICENSES/Apache-2.0.txt`
  unchanged. Keep attribution in `NOTICE` and AI disclosures in
  `AI_DISCLOSURE.md`.
- Preserve third-party terms. Record bundled exceptions in `REUSE.toml`,
  `LICENSES/`, the notice and the licensing check. Use REUSE annotations
  for formats without suitable comments. Never relabel vendor code.
- Run `python3 scripts/check_licenses.py` with the REUSE tool installed.
  Update package metadata and include `LICENSE` and `NOTICE` in distributions.
