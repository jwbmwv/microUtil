# Graphify workflow (optional developer tooling)

Graphify is an external code-knowledge-graph tool, **not a runtime or build dependency**. It can index microUtil's C++ headers, tests, CMake, Kconfig, docs, and, later, the companion repositories to reveal dependency edges and change impact.

Install Graphify separately following its official documentation. In a local shell with Python/uv installed:

~~~sh
uv tool install graphifyy
graphify install
~~~

In a supported AI coding assistant invoke `/graphify .` (Codex may use `$graphify`). The CLI and plugin commands can change between releases; follow the upstream README. Expected artifacts include `graphify-out/graph.html`, `GRAPH_REPORT.md`, and `graph.json`. Do not commit generated graphs by default. Inspect Graphify's extracted versus inferred edges before relying on results.

Suggested questions: Which microUtil headers depend on ETL? What breaks if `microutil/mdspan.hpp` changes? Which tests cover `bit_compress`? Are there any cycles between microUtil and microHAL/micrOSAL/microLA? For cross-repository analysis, index all repositories together when available.

**Status:** Graphify was not executed in the artifact build environment. This document describes a repeatable optional workflow; no graph or report is represented as generated.

Upstream: https://github.com/Graphify-Labs/graphify
