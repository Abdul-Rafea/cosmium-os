#pragma once

// Structs
struct Bounds {
    float width;
    float height;
    float x;
    float y;
};

struct Fonts {
    ImFont* px10 = nullptr;
    ImFont* px20 = nullptr;
    ImFont* px25 = nullptr;
    ImFont* px30 = nullptr;
    ImFont* px40 = nullptr;
    ImFont* px50 = nullptr;
};

// Colors
const ImVec4 COLOR_TRANSPARENT = {0.0f, 0.0f, 0.0f, 0.0f};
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