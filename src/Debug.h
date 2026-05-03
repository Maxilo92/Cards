#pragma once

namespace Debug {
    /**
     * @brief Initializes the crash handler to catch signals like SIGSEGV, SIGILL, etc.
     * and print a stack trace before exiting.
     */
    void InitCrashHandler();

    /**
     * @brief Renders the debug UI window.
     * @param show_demo_window Pointer to a boolean that controls the visibility of the ImGui demo window.
     */
    void RenderUI(bool* show_demo_window);

    /**
     * @brief Logs a message to the internal buffer and stdout.
     * @param fmt Format string.
     */
    void Log(const char* fmt, ...);

    /**
     * @brief Renders the log console window.
     */
    void RenderConsole();
}
