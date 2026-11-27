#pragma once

// Structs
struct Fonts {
    ImFont* small = nullptr; // 10px
    ImFont* medium   = nullptr; // 20px
    ImFont* large   = nullptr; // 30px
    ImFont* xLarge   = nullptr; // 40px
    ImFont* xxLarge   = nullptr; // 50px
};

// Colors
const float COLOR_Black[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
const ImVec4 COLOR_BLACK {0.0f, 0.0f, 0.0f, 1.0f};
const ImVec4 COLOR_WHITE {1.0f, 1.0f, 1.0f, 1.0f};
const ImVec4 COLOR_DARK_GRAY {0.12f, 0.12f, 0.14f, 1.0f};
const ImVec4 COLOR_CRIMSON {0.86f, 0.08f, 0.24f, 1.0f};

// Fonts
inline Fonts fonts;

// Variables
char terminalHistory[1000];
char childterminalOutput[500];