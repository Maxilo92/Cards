# Persistent Logging & Visual Crash Reporting

## Objective
Implement a robust logging and crash reporting system. During normal runtime, logs are visible within an ImGui Console. When a critical crash (e.g., SIGSEGV) occurs, the system writes a comprehensive crash report (including the stack trace and recent logs) to a file and displays a native OS error popup using SDL.

## Scope & Impact
- Enhance `src/Debug.h` and `src/Debug.cpp` with a central logging system (`Debug::Log()`).
- Implement an in-app ImGui "Console/Log" viewer within the Debug window.
- Modify the existing signal handler to:
  1. Dump buffered runtime logs to `cards_crash_report.log`.
  2. Append stack trace to the log file.
  3. Display native OS error message via `SDL_ShowSimpleMessageBox`.
- Update `main.cpp` for demo logging.

## Implementation Steps

### Phase 1: Logging System & ImGui Console
1. **Update `src/Debug.h`**:
   - Add `void Log(const char* fmt, ...);`
   - Add `void RenderConsole();`

2. **Update `src/Debug.cpp`**:
   - Implement log buffer.
   - Implement `Debug::Log()` and `Debug::RenderConsole()`.

### Phase 2: Crash Report Generation
1. **Update `Debug::SignalHandler` in `src/Debug.cpp`**:
   - Write logs + stack trace to `cards_crash_report.log`.
   - Call `SDL_ShowSimpleMessageBox`.

### Phase 3: Integration
1. **Update `src/main.cpp`**:
   - Add initialization logging.
   - Link `RenderConsole()` into the UI loop.
