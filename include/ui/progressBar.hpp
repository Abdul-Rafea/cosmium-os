#pragma once

#include "../../imgui/imgui.h"
#include "../globals.h"

class ProgressBar {
public:
    Bounds bounds;
    float rounding;
    ImVec4 backgroundColor;
    ImVec4 progressColor;
    float progress = 0.0f;
    float duration;

    // Constructors
    ProgressBar(const Bounds& bounds, float rounding, const ImVec4& backgroundColor, const ImVec4& progressColor,
        float duration) 
    {
        this->bounds = bounds;
        this->rounding = rounding;
        this->backgroundColor = backgroundColor;
        this->progressColor = progressColor;
        this->duration = duration;
    }

    // Methods
    void updateProgress(float deltaTime) {
        progress += deltaTime;
    }

    void draw() {
        using namespace ImGui;
        
        SetCursorPos(ImVec2(bounds.x, bounds.y));
        
        PushStyleVar(ImGuiStyleVar_FrameRounding, rounding);
        PushStyleColor(ImGuiCol_FrameBg, backgroundColor);
        PushStyleColor(ImGuiCol_PlotHistogram, progressColor);
        
        ImGui::ProgressBar(
            std::clamp(progress / duration, 0.0f, 1.0f),
            ImVec2(bounds.width, bounds.height),
            ""
        );

        PopStyleColor(2);
        PopStyleVar();
    }
};