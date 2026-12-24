# Changelog

All notable changes to this project are documented here.
The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

## [2.1.0] - 2026-12-24

### Added

- Qt Test unit tests for rendering, escaping, line endings and dialog construction.
- A consumer smoke-test project that verifies the installed `find_package` package.
- GitHub Actions CI: Linux Qt 5 / Qt 6 and Windows MSVC Qt 6.
- Automatic Qt 6 / Qt 5 detection which reuses a Qt already found by the parent project.
- MSVC `/utf-8` compile option propagated through the exported CMake target.
- Bilingual README, hero preview images, a detailed design article, contribution guide and issue templates.

### Changed

- The project version is now `2.1.0`.
- The installed CMake package finds the Qt major version that was used to build it.

## [2.0.0] - 2026-12-24

### Changed

- **Breaking:** version number and changelog are now passed as `QString` arguments; the widget never reads files.
- Rewritten as a single header-only file, `version_help_widget.h`, with inline implementations and no `Q_OBJECT` / moc.
- Added a modern CMake `INTERFACE` target `version_help::widget`, supporting `add_subdirectory`, `FetchContent`, and `install` + `find_package`.

### Removed

- Runtime `version.h` file reading, path searching, Qt resource (`.qrc`) embedding, and the multi-file `version_history` / `version_help_dialog` modules.
