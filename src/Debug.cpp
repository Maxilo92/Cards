#include "Debug.h"
#include "imgui.h"
#include <csignal>
#include <iostream>
#include <unistd.h>
#include <vector>
#include <string>
#include <cstdarg>
#include <cstdio>
#include <fstream>
#include <filesystem>
#include <ctime>
#include <SDL3/SDL.h>

#if defined(__APPLE__) || defined(__linux__)
#include <execinfo.h>
#endif

namespace Debug {

static std::vector<std::string> s_LogBuffer;
static bool s_ScrollToBottom = false;

static void SignalHandler(int sig) {
    const char* sig_name = "UNKNOWN";
    switch (sig) {
        case SIGSEGV: sig_name = "SIGSEGV (Segmentation Fault)"; break;
        case SIGILL:  sig_name = "SIGILL (Illegal Instruction)"; break;
        case SIGABRT: sig_name = "SIGABRT (Abort)"; break;
        case SIGFPE:  sig_name = "SIGFPE (Floating Point Exception)"; break;
    }

    std::cerr << "Error: signal " << sig << " (" << sig_name << ")" << std::endl;

    // Ensure logs directory exists
    std::filesystem::create_directories("logs");

    // Generate timestamped filename
    std::string filename = "logs/crash_report_" + std::to_string(std::time(nullptr)) + ".log";

    std::ofstream report(filename);
    if (report.is_open()) {
        report << "========================================" << std::endl;
        report << "FATAL APPLICATION CRASH REPORT" << std::endl;
        report << "========================================" << std::endl;
        report << "Signal: " << sig << " (" << sig_name << ")" << std::endl;
        report << std::endl;

        report << "--- Application Log ---" << std::endl;
        for (const auto& msg : s_LogBuffer) {
            report << msg << std::endl;
        }
        report << std::endl;

        report << "--- Stack Trace ---" << std::endl;
#if defined(__APPLE__) || defined(__linux__)
        void* array[10];
        size_t size = backtrace(array, 10);
        char** symbols = backtrace_symbols(array, size);
        if (symbols) {
            for (size_t i = 0; i < size; i++) {
                report << symbols[i] << std::endl;
            }
            free(symbols);
        }
#else
        report << "Stack trace not available on this platform." << std::endl;
#endif
        report.close();
    }

    std::string errorMsg = "The application has crashed.\n\nA crash report has been generated at '" + filename + "'.";
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Fatal Error", errorMsg.c_str(), NULL);

    _exit(1);
}

void InitCrashHandler() {
    signal(SIGSEGV, SignalHandler);
    signal(SIGILL, SignalHandler);
    signal(SIGABRT, SignalHandler);
    signal(SIGFPE, SignalHandler);
}

void RenderUI(bool* show_demo_window) {
    ImGui::Begin("Cards Debug");

    ImGuiIO& io = ImGui::GetIO();
    ImGui::Text("Performance:");
    ImGui::Text("  %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);

    ImGui::Separator();

    ImGui::Text("Tools:");
    ImGui::Checkbox("Show ImGui Demo Window", show_demo_window);

    ImGui::Separator();

    if (ImGui::Button("Simulate Crash (SIGSEGV)")) {
        raise(SIGSEGV);
    }

    ImGui::Separator();
    ImGui::Text("Log Console:");
    RenderConsole();

    ImGui::End();
}

void Log(const char* fmt, ...) {
    char buf[1024];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);

    std::string msg(buf);
    s_LogBuffer.push_back(msg);
    std::cout << msg << std::endl;
    s_ScrollToBottom = true;
}

void RenderConsole() {
    if (ImGui::Button("Clear")) {
        s_LogBuffer.clear();
    }
    ImGui::SameLine();
    bool copy_to_clipboard = ImGui::Button("Copy");

    ImGui::BeginChild("LogConsole", ImVec2(0, 0), ImGuiChildFlags_Borders);
    
    if (copy_to_clipboard) {
        ImGui::LogToClipboard();
    }

    for (const auto& msg : s_LogBuffer) {
        ImGui::TextUnformatted(msg.c_str());
    }

    if (s_ScrollToBottom) {
        ImGui::SetScrollHereY(1.0f);
        s_ScrollToBottom = false;
    }

    if (copy_to_clipboard) {
        ImGui::LogFinish();
    }

    ImGui::EndChild();
}

} // namespace Debug
