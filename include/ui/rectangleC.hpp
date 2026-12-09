#pragma once

#include "../../imgui/imgui.h"
#include "../globals.h"

class RectangleC {
private:
    Bounds bounds;
    float rounding;
    ImVec4 color;

public:
    // Constructors
    RectangleC() {
        bounds = {0, 0, 0, 0};
        rounding = 0;
        color = COLOR_TRANSPARENT;
    }
    RectangleC(const Bounds& bounds, float rounding, const ImVec4& color) {
        this->bounds = bounds;
        this->rounding = rounding;
        this->color = color;
    }

    // Set/Get methods
    void setBounds(const Bounds& bounds) {
        this->bounds = bounds;
    }
    Bounds getBounds() {
        return bounds;
    }

    void setRounding(float rounding) {
        this->rounding = rounding;
    }

    void setColor(const ImVec4& color) {
        this->color = color;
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