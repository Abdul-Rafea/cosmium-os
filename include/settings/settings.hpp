#include <string>

#include "../../imgui/imgui.h"
#include "../globals.h"

class SettingsButton {
private:
    bool isActive = true;
    Bounds bounds;
    ImVec4 color;
    std::string text;

public:
    void setText(std::string text) {
        this->text = text;
    }
    
    void setButtonProperties(const Bounds&, const ImVec4& color) {
        this->bounds = bounds;
        this->color = color;
    }

    void draw() {
        ImGui::SetCursorPos(ImVec2(bounds.x, bounds.y));
        
        // ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, height * 0.5f);
        ImGui::PushStyleColor(ImGuiCol_Text, color);
        ImGui::PushFont(fonts.px20);
        if(isActive) {
            ImGui::PushStyleColor(ImGuiCol_Button, COLOR_CRIMSON);
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, COLOR_CRIMSON);
        }
        else {
            ImGui::PushStyleColor(ImGuiCol_Button, COLOR_DARK_GRAY);
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, COLOR_DARK_GRAY);
        }

        // Draw button and handle click
        if (ImGui::Button(text.c_str(), ImVec2(bounds.width, bounds.height))) {
            if(isActive) {
                isActive = false;
            }
            else {
                isActive = true;
            }
        }
    }
};