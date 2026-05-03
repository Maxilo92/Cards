# Project Foundation & Knowledge Vault Setup

## Objective
Establish a robust foundation for a cross-platform ImGui application using SDL3 and CMake, capable of targeting macOS (Metal), Windows, and Linux. Additionally, create an Obsidian-compatible Knowledge Vault to serve as the single source of truth for guidelines, best practices (e.g., using `imgui_demo.cpp`), and architecture documentation.

## Scope & Impact
- Create an Obsidian Vault folder (`Vault/`) structured for Meta, Architecture, Features, and Setup.
- Generate standard guidelines for AI Agents and Human developers within the Vault.
- Set up a CMake-based C++ project structure that integrates ImGui and SDL3.
- Configure the project to support cross-platform builds (macOS via Metal, Linux/Windows via appropriate graphics backends, typically Vulkan or OpenGL/DirectX, though initially we'll ensure the CMake structure allows swapping the rendering backend).
- Create a basic application entry point (`main.cpp`) drawing from ImGui's SDL3 examples.

## Implementation Steps

### Phase 1: Knowledge Vault Setup
1. Create `Vault/` directory structure:
   - `Vault/00_Meta/`
   - `Vault/10_Architecture/`
   - `Vault/20_Features/`
   - `Vault/30_Tech_Stack/`
2. Write initial Vault documents:
   - `Vault/00_Meta/Agent_Instructions.md`: Explicitly instruct agents to always consult `imgui_demo.cpp` for best practices and standard ImGui usage patterns.
   - `Vault/00_Meta/Human_Workflow.md`: Best practices for updating the Vault and communicating intent.
   - `Vault/10_Architecture/App_Structure.md`: Documentation of the CMake + SDL3 + ImGui setup.

### Phase 2: Core App Skeleton Setup
1. Create project directories:
   - `src/` (Source files)
   - `include/` (Header files)
   - `cmake/` (CMake modules)
   - `build/` (Build directory, added to `.gitignore`)
   - `thirdparty/` (For ImGui and SDL3)
2. Move/Setup ImGui:
   - Move necessary ImGui files (and backends for SDL3, Metal, DX11/Vulkan, OpenGL3) from `imgui-1.92.7` into `thirdparty/imgui/`.
3. Fetch/Setup SDL3:
   - Configure CMake to use `FetchContent` to download and integrate SDL3 directly, ensuring seamless cross-platform compilation without requiring pre-installed system binaries where possible.
4. Create `CMakeLists.txt`:
   - Define project (Cards).
   - Setup cross-platform targets (Apple: Metal, Windows: DX11 or OpenGL, Linux: OpenGL or Vulkan).
   - Link SDL3 and ImGui.
5. Create `src/main.cpp`:
   - Implement the application loop based on `imgui/examples/example_sdl3_metal` (with conditional compilation for Windows/Linux backends).

### Phase 3: Build & Verification Scripts
1. Create `build.sh` (Mac/Linux) and `build.bat` (Windows) scripts to simplify the CMake configuration and build process.
2. Add a `.gitignore` tailored for C++, CMake, and macOS/Windows/Linux artifacts.

## Verification
- Verify the Vault structure loads in Obsidian and contains the mandated rules.
- Run the CMake configure step to ensure ImGui and SDL3 dependencies resolve correctly.
- Successfully compile the basic ImGui window on macOS.
