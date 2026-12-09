#include "../imgui/imgui.h"
#include "globals.h"

// UI elements
#include "ui/rectangleC.hpp"

class Terminal {
private:
    RectangleC terminalRectangle;
    // Text history;
    // Text command;

public:
    Terminal(const Bounds& bounds, float rounding, const ImVec4& color)
        : terminalRectangle(bounds, rounding, color) {}

    void draw() {
        terminalRectangle.draw();
    }
};

// Functions
void drawTermial(const float screenWidth, const float screenHeight) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    
    float x = 25;
    float y = 90;
    float width = screenWidth - 50;
    float height = 200;
    float historyY = y + height;
    float historyHeight = 20;
    static char cmdInput[1000] = {};

    draw_list->AddRectFilled(
        ImVec2(x, historyY),
        ImVec2(x + width, historyY + historyHeight),
        ImGui::GetColorU32(COLOR_DARK_GRAY)
    );

    // Set drawing position
    ImGui::SetCursorPos(ImVec2(x, y));
    
    // Input text colors
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
    ImGui::PushStyleColor(ImGuiCol_NavHighlight, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));    
    ImGui::PushStyleColor(ImGuiCol_FrameBg, COLOR_DARK_GRAY);
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.95f, 0.95f, 0.98f, 1.0f));

    ImGui::PushFont(fonts.px20);

    ImGui::InputTextMultiline(
        "##CmdInput",
        cmdInput,
        sizeof(cmdInput),
        ImVec2(width, height),
        ImGuiInputTextFlags_EnterReturnsTrue
    );
    
    // Focus on text box
    ImGui::SetKeyboardFocusHere(-1);

    // Pop matching counts
    ImGui::PopStyleColor(4);
    ImGui::PopFont();
}