# Upstream references

- ETL documentation: https://www.etlcpp.com/docs/ and https://www.etlcpp.com/docs/getting-started/setup/
- ETL expected: https://www.etlcpp.com/docs/utilities/expected/
- ETL ranges: https://github.com/ETLCPP/etl/blob/master/docs/ranges.md
- Kokkos MDSpan: https://github.com/kokkos/mdspan
- Zephyr module guide: https://www.zephyrproject.org/how-to-turn-helper-code-into-a-zephyr-module-2/
- C++29 bit permutations: https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2026/p3104r5
- C++29 shifting: https://isocpp.org/files/papers/P3793R1.html
- Graphify: https://github.com/Graphify-Labs/graphify

Versions must be pinned and recorded before release. No upstream source code is bundled in the ZIP.

The Git submodule entries pin these revisions for local and CI builds.

- ETL 20.50.1, `679e181e5f51a1d93cafa1e4fa9bf8e70deffdcf` (MIT)
- Kokkos MDSpan, `0e4eba59ad53451784b3839bdf98b25fa2d64931` (Apache-2.0 WITH LLVM-exception). The adapter uses `<mdspan/mdspan.hpp>` for the Kokkos namespace. This revision supports Clang builds with `-fno-exceptions`. Upstream commit `3c70cf2` adds an unconditional throw in `mdspan::at()`.

- [Working draft bit operations](https://eel.is/c++draft/bit) and [feature test macros](https://eel.is/c++draft/version.syn)
- [libstdc++ bit feature levels](https://github.com/gcc-mirror/gcc/blob/master/libstdc%2B%2B-v3/include/std/bit)
