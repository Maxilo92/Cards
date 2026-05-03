@echo off
setlocal enabledelayedexpansion

:: Create build directory if it doesn't exist
if not exist build (
    mkdir build
)

:: Navigate to build directory
cd build

:: Run CMake configuration
echo Configuring project with CMake...
cmake ..

:: Build the project
echo Building project...
cmake --build . --config Release

echo Build complete! Executable can be found in the 'build' directory.
pause
