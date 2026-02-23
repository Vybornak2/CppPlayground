# Copilot instructions (CppPlayground)

## Big picture
- **Goal:** learn modern **C++23/26** by building an HPC-flavored C++ core that is importable from Python.
- **Primary dev environment:** Windows host, but **build/run inside WSL2 Ubuntu 24.04 LTS**.
- **Unified toolchain:** use **Pixi** as the single source of truth for compilers, Python, and HPC libs.

## Non-negotiable stack
- **Environment manager:** Pixi (`pixi.toml`), avoid manual PATH/library wiring.
- **Build:** CMake 3.28+ + Ninja, driven by `CMakePresets.json`.
- **Bindings:** **nanobind** (preferred over pybind11).
- **Python tooling:** `uv` (package mgmt) + `scikit-build-core` (build backend).
- **HPC libs:** OpenBLAS/LAPACK + OpenMP; PETSc is optional later.

## Repo conventions for new work
- Default to **C++23**.
- Keep a clean separation:
	- C++ core library targets (reusable without Python)
	- a thin nanobind module wrapping the core
- Prefer dependency discovery via `find_package(...)` (CMake) with libraries provided by Pixi.

## What to learn (and how we want to do things)
- **Toolchain discipline:** treat `pixi.toml` as the single place that defines compilers, Python, and HPC libs.
- **Build system literacy:** prefer reproducible CMake Presets; keep targets small and composable.
- **Performance mindset:** write a clear baseline first, then optimize with measurements.
- **FFI design:** expose a small, stable Python API; keep core computation in C++ targets.
- **Correctness & safety:** rely on sanitizers in debug builds, plus `clang-tidy`/`clang-format` in the normal workflow.

## Preferred project shape (when scaffolding)
- `pixi.toml`: compiler + `cmake` + `ninja` + `python` + `nanobind` + `uv` + HPC libs (at least LAPACK + OpenBLAS + OpenMP)
- `pyproject.toml`: `scikit-build-core`
- `CMakeLists.txt`: C++23 + `nanobind_add_module(...)`, links `LAPACK::LAPACK`
- `src/bridge.cpp`: nanobind module entrypoint (Python-facing)
- `src/core/…`: computation kernels / data structures (C++-only)

## Debug/safety workflow
- Debug preset enables **ASan + UBSan**.
- Static analysis/formatting uses **clang-tidy** / **clang-format** (ideally wired through CMake targets/presets).