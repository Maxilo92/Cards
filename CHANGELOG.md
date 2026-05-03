# Changelog

All notable changes to this project will be documented in this file.

## [0.1.9] - 2026-05-03
### Changed
- Refined crash reporting system:
    - Crash reports are now stored in a dedicated `logs/` directory.
    - Filenames now include a Unix timestamp for uniqueness (e.g., `logs/crash_report_1714742400.log`).
    - Updated `.gitignore` to exclude the `logs/` directory and all `.log` files.

## [0.1.8] - 2026-05-03
### Added
- Integrated `Debug::Log` throughout `main.cpp` for better visibility during application startup.
- Added detailed initialization logs for SDL, Window creation, and ImGui backends.
- Updated `Vault/10_Architecture/App_Structure.md` with documentation for the Debug & Crash Handling system.

## [0.1.7] - 2026-05-03
### Added
- Enhanced crash reporting system:
    - Automatic generation of `cards_crash_report.log` upon fatal signals.
    - Crash reports include signal details, application log history, and stack traces.
    - Native SDL3 message box notification for fatal errors.

## [0.1.6] - 2026-05-03
### Added
- Persistent logging system in `Debug` namespace.
- ImGui-based log console with auto-scroll, clear, and copy-to-clipboard functionality.
- Integrated log console into the debug UI.

## [0.1.5] - 2026-05-03
### Added
- Core debug module (`src/Debug.h`, `src/Debug.cpp`) with crash handler and debug UI.
- Integrated debug UI into `main.cpp`.
- Updated `CMakeLists.txt` to include the new debug module.

## [0.1.4] - 2026-05-03
### Fixed
- CMake error: Enabled `OBJCXX` language to support macOS Metal backend.

## [0.1.3] - 2026-05-03
### Added
- `run.sh` script for unified build and execution.
- Build verification and environment check.

## [0.1.2] - 2026-05-03

### Added
- Build scripts `build.sh` (macOS/Linux) and `build.bat` (Windows) for automated CMake builds.

### Changed
- Verified project structure and metadata.

## [0.1.1] - 2026-05-03

### Added
- Application entry point `src/main.cpp` with unified SDL3 + Metal (macOS) / OpenGL3 (others) support.
- Finalized `CMakeLists.txt` with executable target and system framework linking for macOS.
- Initialized `VERSION` and `CHANGELOG.md`.

### Changed
- Updated `CMakeLists.txt` to include `src/main.cpp` and link against necessary backends.
