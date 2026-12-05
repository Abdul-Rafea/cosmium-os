#pragma once

#include "../../imgui/imgui.h"
#include "../globals.h"

class RectangleC {
private:
    Bounds bounds;
    float rounding = 0;
    ImVec4 color;

public:
    RectangleC(const Bounds& bounds, float rounding, const ImVec4& color) {
        this->bounds = bounds;
        this->rounding = rounding;
        this->color = color;
    }

    Bounds getBounds() {
        return bounds;
    }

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