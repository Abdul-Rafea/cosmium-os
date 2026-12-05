#pragma once

#include <string>

#include "../../imgui/imgui.h"
#include "../globals.h"

class Text {
private:
    Bounds bounds;
    std::string text;
    ImVec4 color;
    ImFont* font;

public:
    Text() {
        bounds = {0, 0, 0, 0};
        text = "";
        color = {0.0f, 0.0f, 0.0f, 0.0f};
        font = nullptr;
    }
    Text(const Bounds& bounds, const std::string& text, const ImVec4& color, ImFont* font) {
        this->bounds = bounds;
        this->text = text;
        this->color = color;
        this->font = font;
    }

    void setText(const std::string& text) {
        this->text = text;
    }

    void draw() {
        using namespace ImGui;

        SetCursorPos(ImVec2(bounds.x, bounds.y));
        PushStyleColor(ImGuiCol_Text, color);
        PushFont(font);

        TextUnformatted(text.c_str());

        PopFont();
        PopStyleColor();
    }
};