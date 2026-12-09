#pragma once

#include <string>

#include "../../imgui/imgui.h"
#include "../globals.h"

class Text {
private:
    float x;
    float y;
    std::string text;
    ImVec4 color;
    ImFont* font;

public:
    // Constructors
    Text() {
        x = 0.0f;
        y = 0.0f;
        text = "";
        color = COLOR_TRANSPARENT;
        font = nullptr;
    }
    Text(float x, float y, const std::string& text, const ImVec4& color, ImFont* font) {
        this->x = x;
        this->y = y;
        this->text = text;
        this->color = color;
        this->font = font;
    }

    // Set/Get methods
    void setXY(float x, float y) {
        this->x = x;
        this->y = y;
    }

    void setText(const std::string& text) {
        this->text = text;
    }

    void setColor(const ImVec4& color) {
        this->color = color;
    }

    void setFont(ImFont* font) {
        this->font = font;
    }

    // Methods
    void draw() {
        using namespace ImGui;

        SetCursorPos(ImVec2(x, y));
        PushStyleColor(ImGuiCol_Text, color);
        PushFont(font);

        TextUnformatted(text.c_str());

        PopFont();
        PopStyleColor();
    }
};