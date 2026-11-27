#include <windows.h>
#include <iostream>

// Stream handles
namespace {
    FILE* consoleOut = nullptr;
    FILE* consoleErr = nullptr;
    FILE* consoleIn  = nullptr;
}

void openDebugConsole() {
    // Open console
    if (!AllocConsole()) {
        throw std::runtime_error("Failed to open debug console");
    };

    // Increase console buffer height
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi = {};
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
        COORD bufferSize;
        bufferSize.X = (std::max)(csbi.dwSize.X, static_cast<SHORT>(120));
        bufferSize.Y = (std::max)(csbi.dwSize.Y, static_cast<SHORT>(4000));
        SetConsoleScreenBufferSize(hOut, bufferSize);
    }

    // Set title
    SetConsoleTitleW(L"Debug Console");

    // Redirect standard c streams
    freopen_s(&consoleOut, "CONOUT$", "w", stdout);
    freopen_s(&consoleErr, "CONOUT$", "w", stderr);
    freopen_s(&consoleIn,  "CONIN$",  "r", stdin);

    // Sync c++ iostream with the reopened c streams
    std::ios::sync_with_stdio(true);
    std::cout.clear();
    std::cerr.clear();
    std::cin.clear();
}

void closeDebugConsole() {
    // Close and flush opened streams
    if (consoleOut) { 
        fclose(consoleOut);
        consoleOut = nullptr;
    }

    if (consoleErr) {
        fclose(consoleErr);
        consoleErr = nullptr;
    }

    if (consoleIn) {
        fclose(consoleIn);
        consoleIn  = nullptr; 
    }

    // Destroy Console
    FreeConsole();
}