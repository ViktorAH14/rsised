<div align="center">
  <img src="./src/rsised/images/icons/car-48.png" alt="RSiSed logo" width="48"/>
  <h1>RSiSed</h1>
</div>

**English** | [Русский](README_RU.md)

RSiSed is an application designed for the deployment of forces and resources in case of fire.

## Features
<!-- Add a short feature list here if desired -->

## Building

> **Full build guide:** toolchain requirements, distro prerequisites, coverage and documentation workflows — see [BUILDING.md](BUILDING.md).


### CMake

Uses the system Qt 6.

**Linux:**

```bash
cmake --preset linux-debug      # or linux-release / linux-profile
cmake --build --preset linux-debug
ctest --preset linux-debug
```

**Windows:** presets `win-msvc-release` (Visual Studio + Ninja) and `win-mingw-release`.

Intermediate files go to `build-cmake/<preset>/`; final artifacts are placed in `bin/<os>/<config>/` and `lib.<os>/` — the source tree stays clean, no special IDE settings required.

**Documentation** (requires doxygen):

```bash
cmake --build --preset linux-release --target docs
# output: doc/dev/dox/html
```

**Test coverage** (requires lcov; profile builds only):

```bash
cmake --build --preset linux-profile --target coverage
# report: coverage/html/index.html
```

## Installation

The project supports the standard CMake install workflow (`make install` /
`cmake --install`).

**Linux:**

```bash
cmake --preset linux-release
cmake --build --preset linux-release
cmake --install build-cmake/linux-release --prefix /usr/local
```

This installs:

- `rsised` executable to `<prefix>/bin`
- `rsised.desktop` entry to `<prefix>/share/applications`
- application icons to `<prefix>/share/icons/hicolor/`

After installation the application appears in the desktop menu; launch it
via the `rsised` command or the desktop environment's application list.

**Custom prefix:** pass `--prefix <path>` (or `-DCMAKE_INSTALL_PREFIX=<path>`
at configure time) to install anywhere — e.g. `--prefix ~/.local` for a
user-local install without root privileges.

**Uninstall:** CMake generates an `uninstall` script alongside the manifest:

```bash
cmake --install build-cmake/linux-release --prefix /usr/local
xargs rm < build-cmake/linux-release/install_manifest.txt   # manual removal
```

(An `uninstall` target can be added later if needed.)

**Windows:** build with the `win-msvc-release` or `win-mingw-release` preset;
the executable embeds its version metadata and icon automatically
(generated `rsised.rc`).


## Contributing

We welcome contributions! Before opening an Issue or submitting a Pull Request, please read [CONTRIBUTING.md](CONTRIBUTING.md). It covers:

- How to choose the right template for Issues and PRs.
- Cross-platform verification requirements (Linux/Windows).
- Qt-specific guidelines: DPI-safe layouts, CMake presets, performance fixes.

## Bug Reports

Please report bugs via [GitHub Issues](https://github.com/ViktorAH14/rsised/issues).

## Pull Requests

Submit your changes via [GitHub Pull Requests](https://github.com/ViktorAH14/rsised/pulls).

## License

**RSiSed** is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

**RSiSed** is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
[GNU General Public License](https://www.gnu.org/licenses/gpl-3.0.html) for more details.

You should have received a copy of the GNU General Public License
along with this program. If not, see <https://www.gnu.org/licenses/>.
