# BUILDING — How to Build RSiSed

## Reference toolchain

The stack below is verified to build the project as-is on Manjaro (Arch rolling release):

| Component | Version | Notes |
|-----------|---------|-------|
| Qt        | 6.12    | system-wide installation, **no vendored copy** (`CMAKE_PREFIX_PATH` is removed by the presets) |
| GCC       | 16.2.1  | other GCC/Clang versions with C++20 support should work, but are not reference-verified |
| CMake     | >= 3.25 | required by the presets schema (v6); reference-verified on 4.5.0 |
| Ninja     | any recent | the generator used by all presets |
| Standard  | C++20   | **enforced** via `CMAKE_CXX_STANDARD_REQUIRED ON` in `cmake/CommonSettings.cmake` |

For coverage reports: `lcov` and `genhtml` must be installed.
For documentation builds: `doxygen` must be installed.

## Prerequisites (Manjaro / Arch Linux)

```bash
sudo pacman -Syu base-devel cmake ninja qt6-base qt6-svg lcov doxygen
```

- `base-devel` — includes GCC, `make`, `pkgconf`, and other essential build tools.
- `cmake` + `ninja` — the build system and the generator used by the presets.
- `qt6-base` — the core Qt 6 modules: Core, Gui, Widgets, Xml, PrintSupport.
- `qt6-svg` — the `Qt6::Svg` module (SVG figure loading).
- `lcov` — supplies `lcov` and `genhtml` for generating coverage reports.
- `doxygen` — used to generate project documentation.

> **Note:** on Arch-based distros Qt is split into multiple packages; the list
> above covers exactly the modules the project links against. If new modules
> are added later (e.g. `qt6-multimedia`, `qt6-webengine`), install the
> corresponding packages as well.

## Prerequisites (Windows)

Two supported toolchains, matching the presets:

- **`win-msvc-release` (reference):** Visual Studio 2022 (or Build Tools) with
  the *Desktop development with C++* workload — this provides MSVC, Ninja and
  the Windows SDK. Qt 6.10+ is expected on a standard install path (the
  online installer or `aqt`).
- **`win-mingw-release`:** MSYS2 with the mingw-w64 GCC toolchain and Qt 6
  packages (`pacman -S mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
  mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-qt6-svg`).

NSIS is required only for the package target (`--target package`), not for
plain builds: https://nsis.sourceforge.io/

## Build via presets

The project is built with CMake only, through the presets defined in `CMakePresets.json`:

```bash
# Configure + build (debug)
cmake --preset linux-debug
cmake --build --preset linux-debug

# Release
cmake --preset linux-release
cmake --build --preset linux-release

# Profile (for coverage)
cmake --preset linux-profile
cmake --build --preset linux-profile
```

On Windows the same commands apply with `win-msvc-release` or
`win-mingw-release` (in the MSVC case, run them from a *Developer Command
Prompt*, or let the IDE open the preset).

Build outputs go to `bin/<os>/<config>/` and `lib.<os>/`; intermediate files stay in the build directory and never pollute the source tree.

## Running tests

```bash
cmake --preset linux-debug
cmake --build --preset linux-debug
ctest --preset linux-debug
```

All unit tests are expected to pass.

## Coverage report

```bash
cmake --preset linux-profile
cmake --build --preset linux-profile --target coverage
```

The HTML report is generated at `coverage/html/index.html` (requires `lcov` / `genhtml`).

## Documentation

```bash
cmake --build --preset linux-release --target docs
```

The documentation is generated at `doc/dev/dox/html` (requires `doxygen`).

## Version resolution and shallow clones

The project version is derived from git tags by `cmake/Version.cmake`.

> **Note for CI:** shallow clones (`actions/checkout` with default `fetch-depth: 1` or `git clone --depth=1`) do not fetch tags. In that case `git describe --abbrev=0` fails and the version falls back to `0.0.0`. CI workflows must fetch tags, e.g.:

```yaml
- uses: actions/checkout@v7
  with:
    fetch-depth: 0   # or: fetch-tags: true
```
