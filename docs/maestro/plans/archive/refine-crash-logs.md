# Refine Crash Reporting: Dedicated Logs Folder

## Objective
The user has opted against automated GitHub uploads due to security complexities. Instead, crash reports will remain local but must be organized into a dedicated `logs/` directory rather than cluttering the project root. To prevent overwriting, the crash report filename will include a timestamp.

## Scope & Impact
- Modify `src/Debug.cpp` to utilize C++17 `std::filesystem` to ensure a `logs/` directory exists.
- Update the crash report filename to include a timestamp (e.g., `logs/crash_report_<timestamp>.log`).
- Update the native SDL error popup to point the user to the correct, newly generated file.
- Update `.gitignore` to ignore the `logs/` directory.

## Implementation Steps

### Phase 1: Directory Management & Timestamping
1. **Update `src/Debug.cpp`**:
   - Include `<filesystem>` and `<ctime>`.
   - In `SignalHandler()`:
     - Use `std::filesystem::create_directories("logs");` to ensure the target folder exists.
     - Generate a filename using the current Unix timestamp: `std::string filename = "logs/crash_report_" + std::to_string(std::time(nullptr)) + ".log";`
     - Update the `std::ofstream` to use this new filename.
     - Update the `SDL_ShowSimpleMessageBox` message to dynamically include the new filename.

### Phase 2: Repository Maintenance
1. **Update `.gitignore`**:
   - Add `/logs/` to prevent generated crash logs from being committed.
   - Delete old `cards_crash_report.log`.

### Phase 3: Validation
1. Build and verify build success.
