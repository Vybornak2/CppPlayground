# CppPlayground

A modern C++23 learning environment focused on bridging the gap between high-performance C++ and Python. This project serves as a sandbox for mastering HPC libraries, memory safety, and streamlined toolchains without the traditional "linking nightmare."

## Project goals

* **Modernity:** Utilize C++23/26 standards (Modules, std::expected, std::print).
* **Integration:** Seamlessly expose performance-critical logic to Python via nanobind.
* **Safety:** Aim for "Rust-like" confidence using sanitizers (ASan/UBSan) and static analysis (clang-tidy).
* **Simplicity:** Replace stitched-together toolchains with Pixi for unified dependency management.

---

## The stack

| Component            | Tool                                      |
| :------------------- | :---------------------------------------- |
| **OS Environment** | WSL2 (Ubuntu 24.04 LTS)                  |
| **Environment Manager**| Pixi (Manages C++, Python, & Libs)      |
| **Build System** | CMake 3.28+ & Ninja                      |
| **Language** | C++23 & Python 3.12+                     |
| **Binding Glue** | Nanobind                                 |
| **HPC Libraries** | OpenBLAS, LAPACK, OpenMP (PETSc later)   |

Notes:

* Python packaging/build: `scikit-build-core`.
* Python package management: `uv`.

---

## Getting started

Prereqs:

* Windows 11 + WSL2 with Ubuntu 24.04 LTS
* VS Code with the WSL extension and the C/C++ Extension Pack

### Environment setup

Ensure you are inside your WSL2 instance. Install Pixi and initialize the environment:

```bash
# Install Pixi (if not already installed)
curl -fsSL https://pixi.sh/install.sh | bash

# Install all dependencies (Compiler, Python, Math libs)
pixi install
```

### Build

We use `scikit-build-core` to bridge the C++ and Python worlds, and `uv` for Python package management. To build the extension in editable mode:

```bash
pixi run uv pip install --no-build-isolation -e .
```

This assumes `uv` is part of the Pixi environment (i.e., declared in `pixi.toml`).

If you prefer a pure CMake workflow (useful when iterating on C++ only), use CMake presets:

```bash
pixi run cmake --preset debug
pixi run cmake --build --preset debug
```

### Test

The project uses a dual-testing strategy:

* Python Tests: Use pytest to verify the high-level API.
* C++ Tests: Use Catch2 for unit-level verification.

```bash
# Run Python tests
pixi run pytest

# Run C++ tests (via CMake)
pixi run ctest --preset debug
```

If CTest presets are not set up yet, use `pixi run ctest --test-dir build` for a configured build directory.

## Learning workflows

### Memory safety (sanitizer loop)

To catch memory bugs early, use the Debug preset with sanitizers enabled:

```bash
pixi run cmake --preset debug
pixi run cmake --build --preset debug
pixi run ctest --preset debug
```

If your C++ code attempts an illegal memory access, the program will crash with a descriptive backtrace—mimicking the safety feedback of Rust.

## Python integration

Your C++ logic resides in src/. Once compiled, you can import it in Python as naturally as any other module:

```python
import cpp_playground as cpp

result = cpp.optimized_math_op(data)
print(f"Result from C++: {result}")
```

The nanobind module name is defined by the CMake target; keep it stable to avoid confusing imports.

## Structure

* pixi.toml         - The "Manifest" (Replaces requirements.txt, vcpkg, and apt).
* pyproject.toml    - Modern Python packaging metadata.
* CMakeLists.txt    - C++ build definition.
* CMakePresets.json - Reproducible configure/build/test presets (Debug enables ASan/UBSan).
* src/bridge.cpp    - Nanobind module entrypoint (Python-facing).
* src/core/         - C++ core kernels/types (HPC-focused, reusable without Python).
* tests/            - Python and C++ test suites.

## Troubleshooting

Path issues? Always run commands through `pixi run <command>` or enter the shell with pixi shell.

IntelliSense? Ensure VS Code is connected to WSL and that the C/C++ extension is pointing to the `compile_commands.json` generated in the build folder.

Debugging (WSL): use the repo's `.vscode/launch.json` for mixed-mode debugging (step from Python into C++), when present.

Static analysis/formatting: the intended workflow is `clang-tidy` and `clang-format` driven through CMake (typically wired via presets/targets once the scaffolding is in place).
