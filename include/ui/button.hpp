#include <string>
#include <funcr>

#include "../../imgui/imgui.h"
#include "../globals.h"

class Button {
private:
    Bounds bounds;
    float rounding;
    ImVec4 backgroundcolor;
    ImVec4 hoverColor;
    std::string text;
    ImVec4 textColor;
    ImFont* font;
public:
    Button(const Bounds& bounds, float rounding, const std::string& text, const ImVec4& backgroundColor,
        const ImVec4& hoverColor, const ImVec4& textColor, ImFont* font) 
    {
        this->bounds = bounds;
        this->rounding = rounding;
        this->text = text;
        this->backgroundcolor = backgroundColor;
        this->hoverColor = hoverColor;
        this->textColor = textColor;
        this->font = font;
    }
    Button(const Bounds& bounds, float rounding, const ImVec4& hoverColor) {
        this->bounds = bounds;
        this->rounding = rounding;
        this->backgroundcolor = COLOR_TRANSPARENT;
        this->hoverColor = hoverColor;
        this->text = " ";
        this->textColor = COLOR_TRANSPARENT;
        this->font = nullptr;
    }

    void draw() {
        ImGui::SetCursorPos(ImVec2(bounds.x, bounds.y));
        
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, rounding);
        ImGui::PushStyleColor(ImGuiCol_Text, textColor);
        ImGui::PushStyleColor(ImGuiCol_Button, backgroundcolor);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, hoverColor);
        ImGui::PushFont(font);

        // Draw button and handle click
        if (ImGui::Button(text.c_str(), ImVec2(bounds.width, bounds.height))) {
            
        }
        
        ImGui::PopFont();
        ImGui::PopStyleColor(3);
        ImGui::PopStyleVar();
    }
};