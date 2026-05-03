# App Structure

The **Cards** application is built with a focus on performance, native feel on macOS, and cross-platform maintainability.

## Core Tech Stack

- **Windowing & Input**: SDL3
- **UI Framework**: Dear ImGui
- **Rendering Backend**:
  - **macOS**: Metal
  - **Windows/Linux**: Vulkan or DirectX 11 (via SDL3/ImGui backends)
- **Build System**: CMake

## Directory Structure

- `src/`: Application source code.
- `thirdparty/`: External dependencies (managed as submodules or local copies).
  - `imgui-1.92.7/`: Dear ImGui core and backends.
- `assets/`: Icons, fonts, and other static resources.
- `Vault/`: Project knowledge base (Obsidian-compatible).

## Dependency Management

We follow a `thirdparty/` approach for dependency management to ensure build reproducibility and ease of setup. Dependencies should be integrated into the CMake build system.

## Architectural Patterns

- **Layered UI**: Use ImGui to create a modular UI where different panels or views are handled by dedicated classes or functions.
- **Event Driven**: Leverage SDL3's event system for handling system and user inputs.
- **Platform Abstraction**: Keep platform-specific code isolated within the rendering backends or specific utility modules.

## Debug & Crash Handling

The application includes a built-in debug system (`Debug.h/cpp`) that provides:

- **Crash Reporting**: Automatically catches signals (SIGSEGV, SIGILL, etc.) and prints a stack trace to the console before exiting.
- **In-Game Console**: A dedicated ImGui window that displays application logs in real-time.
- **Logging**: A `Debug::Log` utility that mirrors output to both the standard output and the in-game console.
- **Debug UI**: A centralized menu (accessible via the main menu bar) to toggle debug tools and the ImGui demo window.
