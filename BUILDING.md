# BUILDING — How to Build RSiSed

## Reference toolchain

The stack below is verified to build the project as-is on Manjaro (Arch rolling release):

| Component | Version | Notes |
|-----------|---------|-------|
| Qt        | 6.12    | system-wide installation, **no vendored copy** (`CMAKE_PREFIX_PATH` is removed by the presets) |
| GCC       | 16.2.1  | other GCC/Clang versions with C++20 support should work, but are not reference-verified |
| CMake     | >= 3.25 | required by the presets schema (v6); reference-verified on 4.5.0 |
| Standard  | C++20   | **enforced** via `CMAKE_CXX_STANDARD_REQUIRED ON` in `cmake/CommonSettings.cmake` |

For coverage reports: `lcov` and `genhtml` must be installed.
For documentation builds: `doxygen` must be installed.

## Prerequisites (Manjaro / Arch Linux)

```bash
sudo pacman -Syu base-devel cmake qt6-base lcov doxygen
```

- `base-devel` — includes GCC, `make`, `pkgconf`, and other essential build tools.
- `qt6-base` — the core Qt 6 package, providing the modules required for the build.
- `lcov` — supplies `lcov` and `genhtml` for generating coverage reports.
- `doxygen` — used to generate project documentation.

> **Note:** On Arch-based distros Qt is split into multiple packages; `qt6-base` covers the core modules. If the project uses additional Qt modules (e.g. `qt6-multimedia`, `qt6-webengine`), install the corresponding packages as well.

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
- uses: actions/checkout@v4
  with:
    fetch-depth: 0   # or: fetch-tags: true
```
