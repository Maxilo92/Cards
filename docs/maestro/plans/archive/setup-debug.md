# Debug Infrastructure & Crash Handling

## Objective
Implement a modular debugging system that catches critical application crashes (printing a stack trace) and provides a dedicated ImGui-based Debug UI for runtime metrics, keeping `main.cpp` clean.

## Scope & Impact
- Create `src/Debug.h` and `src/Debug.cpp` to encapsulate debug logic.
- Implement a cross-platform signal handler catching `SIGSEGV`, `SIGILL`, `SIGABRT`, and `SIGFPE`.
- On POSIX systems (macOS/Linux), use `<execinfo.h>` to print a backtrace to `stderr` upon crashing. On Windows, output a basic error message.
- Create an ImGui "Debug Tools" window tracking FPS, Frame Time, and providing toggles for the ImGui Demo Window or a simulated crash.
- Integrate `Debug::Init()` and `Debug::RenderUI()` into the `main.cpp` loop.
- Update `CMakeLists.txt` to compile `src/Debug.cpp`.

## Implementation Steps

### Phase 1: Core Debug Module
1. Create `src/Debug.h`:
   - Define `namespace Debug`.
   - Declare `void InitCrashHandler()`.
   - Declare `void RenderUI(bool* show_demo_window)`.

2. Create `src/Debug.cpp`:
   - Implement signal handlers. When a signal is caught, print the signal number and a backtrace to `stderr`, then call `exit(1)`.
   - Implement `RenderUI()` using `ImGui::Begin("Cards Debug")`. Include basic metrics (`ImGui::GetIO().Framerate`) and the toggle for the ImGui Demo Window. Add a "Simulate Crash (SIGSEGV)" button for testing.

### Phase 2: Integration
1. Update `CMakeLists.txt`:
   - Add `src/Debug.cpp` to the `Cards` executable sources.

2. Update `src/main.cpp`:
   - `#include "Debug.h"`
   - Call `Debug::InitCrashHandler()` immediately after SDL initialization.
   - Replace the inline "Hello, Cards!" window logic with a call to `Debug::RenderUI(&show_demo_window)`.

### Phase 3: Validation
1. Build the application using `./run.sh`.
2. Verify the "Cards Debug" window appears.
3. Test the "Simulate Crash" button and verify a backtrace is printed to the terminal before the app exits.
