#pragma once

#include "../../imgui/imgui.h"
#include "../globals.h"

class RectangleC {
public:
    Bounds bounds;
    ImVec4 color;
    float rounding;

    // Constructors
    RectangleC() {
        bounds = {0.0f, 0.0f, 0.0f, 0.0f};
        rounding = 0.0f;
        color = COLOR_TRANSPARENT;
    }
    RectangleC(const Bounds& bounds, const ImVec4& color, float rounding = 0.0f) {
        this->bounds = bounds;
        this->color = color;
        this->rounding = rounding;
    }

    // Methods
    void draw() {
        using namespace ImGui;

        ImDrawList* drawList = GetWindowDrawList();

        drawList->AddRectFilled(
            ImVec2(bounds.x, bounds.y),
            ImVec2(bounds.x + bounds.width, bounds.y + bounds.height),
            ColorConvertFloat4ToU32(color),
            rounding,
            ImDrawFlags_RoundCornersAll
        );
    }
};