#pragma once

#include <string>
#include <functional>

#include "../../imgui/imgui.h"
#include "../globals.h"
#include "png.hpp"

class Button {
public:
    Bounds bounds;
    ImVec4 backgroundColor;
    ImVec4 hoverColor;
    ImVec4 clickColor;
    float rounding;
    std::function<void()> onClick;

    // Constructors
    Button() {
        bounds = {0, 0, 0, 0};
        rounding = 0;
        backgroundColor = COLOR_TRANSPARENT;
        hoverColor = COLOR_TRANSPARENT;
    }

    Button(const Bounds& bounds, const ImVec4& backgroundColor, const ImVec4& hoverColor, const ImVec4& clickColor,
        const std::function<void()>& onClick, float rounding)
    {
        this->bounds = bounds;
        this->rounding = rounding;
        this->backgroundColor = backgroundColor;
        this->hoverColor = hoverColor;
        this->clickColor = clickColor;
        this->onClick = onClick;
    }

    // Methods
    void draw() {
        using namespace ImGui;
        
        SetCursorPos(ImVec2(bounds.x, bounds.y));
        
        PushStyleVar(ImGuiStyleVar_FrameRounding, rounding);
        PushStyleColor(ImGuiCol_Button, backgroundColor);
        PushStyleColor(ImGuiCol_ButtonHovered, hoverColor);
        PushStyleColor(ImGuiCol_ButtonActive, clickColor);

        // Draw button and handle click
        bool button = ImGui::Button("##button", ImVec2(bounds.width, bounds.height));
        if (button && onClick) {
            onClick();
        }
        
        PopStyleColor(3);
        PopStyleVar();
    }   
};

class TextButton : public Button {
public:
    std::string text;
    ImVec4 textColor;
    ImFont* font;

    // Constructors
    TextButton(const Bounds& bounds, const ImVec4& backgroundColor, const ImVec4& hoverColor, const ImVec4& clickColor,
        const std::function<void()> onClick, const std::string& text, const ImVec4& textColor,
        ImFont* font, float rounding = 0.0f) 
        : Button(bounds, backgroundColor, hoverColor, clickColor, onClick, rounding)
    {
        this->text = text;
        this->textColor = textColor;
        this->font = font;
    }

    // Methods
    void draw() {
        using namespace ImGui;
        
        SetCursorPos(ImVec2(bounds.x, bounds.y));
        
        PushStyleVar(ImGuiStyleVar_FrameRounding, rounding);
        PushStyleColor(ImGuiCol_Button, backgroundColor);
        PushStyleColor(ImGuiCol_ButtonHovered, hoverColor);
        PushStyleColor(ImGuiCol_ButtonActive, clickColor);
        PushStyleColor(ImGuiCol_Text, textColor);
        PushFont(font);

        // Draw button and handle click
        if (ImGui::Button(text.c_str() , ImVec2(bounds.width, bounds.height)) && onClick) {
            onClick();
        }
        
        PopFont();
        PopStyleColor(4);
        PopStyleVar();
    }
};

class PngButton : public Button, public Png {
public:
    float padding;

    // Constructors
    PngButton(const Bounds& bounds, const std::wstring& path, const ImVec4& backgroundColor,
        const ImVec4& hoverColor, const ImVec4& clickColor, const std::function<void()>& onClick,
        float padding = 0.0f, float rounding = 0.0f) : 
        Button({bounds.width + padding, bounds.height + padding,
            bounds.x - (padding * 0.5f), bounds.y - (padding * 0.5f)},backgroundColor,hoverColor, clickColor,
            onClick, rounding),
        Png(bounds, path) {}

    // Methods
    void draw() {
        Button::draw();
        Png::draw();
    }
};