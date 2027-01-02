# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Fixed

- Eliminate duplicate QLayout assignments and correct dark yellow color
  in WallSetting dialog (#43)
- Close leaks in clearPie, editorLostFocus, copy staging and WallSetting (#37)
- Use p_trailerPowderShape in constructor test instead of freed p_trailerShape (#46)
- Exclude SizeGripShape and its handles from setSelectableItems (#45)

### Build System

- Add release workflow and Arch PKGBUILD template
- Register the .rse MIME type for file managers
- Install NSIS in the release workflow
- Drop unused Core5Compat dependency
- Bump Qt to 6.12, drop qt5compat module

## [0.2.0] - 2026-12-07

### Breaking Changes

- Changed writing to and reading from file for walls and doors.

### Added

- Migrated the build system from qmake to CMake (all qmake project files removed).
- Install rules for the executable, `rsised.desktop` entry and hicolor icon set (closes #21).
- Versioned Windows resource template (`rsised.rc.in`) with embedded icon and metadata (closes #21).
- `EquipmentShape` class with the factory method and the `NosepieceShape` implementation.
- `AdaptedTechniqueShape` class.
- `AmbulanceShape` and `PoliceShape` classes.
- Auto ladder shape.
- Crank lift shape.
- Telescopic lift car shape.
- Tracked vehicle.
- Fire train.
- Fire plane and fire seaplane.
- Helicopter.
- Fire boat and fire ship.
- Fire trailer.
- Staff car.
- Fire laboratory.
- Waterproof car.
- Gas and smoke protection vehicle.
- Fire tank.
- Gas-water extinguishing vehicle.
- Carbon dioxide extinguishing vehicle.
- Powder extinguishing vehicle.
- Water-emulsion extinguishing vehicle.
- Combined extinguishing vehicle.
- Foam extinguishing vehicle.
- Airfield fire truck (aerodrome car shape).
- Lafet car and lafet-tanker shapes.
- Fire pumping station.
- Smoke exhaust car shape.
- Fire-technical shape.
- Vehicle connection shape.
- Hose car shape.
- Emergency car shape.
- First aid car shape.
- Pump-hose car shape.
- Powder trailer.
- Mobile and portable motopumps.
- Stairs and stairwell shapes.
- Open and window shapes.
- Binding of windows, doors and openings to walls.
- Linking of walls to each other.
- Wall connection.
- A dialog for setting wall parameters.
- The ability to draw sectors.
- Foam stems.
- Transformations of shapes.
- Application icons in SVG format.
- Test coverage support for CMake builds.

### Changed

- Migrated from Qt5 to Qt6.
- Moved libshapes translations into the shapes library.
- Single-language Doxygen build (`Doxyfile_en` renamed to `Doxyfile`).
- Restructured CHANGELOG.md to the Keep a Changelog format;
  new entries are generated from Conventional Commits by git-cliff.

### Documentation

- BUILDING.md build guide; installation sections in README and README_RU (closes #21).
- Issue and PR template system; contributing guide updated for CMake.

### Fixed

- SIGABRT when removing `TechnicsShape` and `DoorShape`.
- Copying of walls.
- Errors related to multiple deletion of shapes.
