#include "../../imgui/imgui.h"
#include "../globals.h"

class LoadingBar {
private:
    Bounds bounds;
    float rounding;
    ImVec4 backgroundColor;
    ImVec4 progressColor;
    float progress = 0.0f;
    float duration;

public:
    LoadingBar(const Bounds& bounds, float rounding, const ImVec4& backgroundColor, const ImVec4& progressColor,
        float duration) 
    {
        this->bounds = bounds;
        this->rounding = rounding;
        this->backgroundColor = backgroundColor;
        this->progressColor = progressColor;
        this->duration = duration;
    }

    float getProgress() {
        return progress;
    }

    float getDuration() {
        return duration;
    }

    void updateProgress(float deltaTime) {
        progress += deltaTime;
    }

    void draw() {
            ImGui::SetCursorPos(ImVec2(bounds.x, bounds.y));
            
            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, rounding);
            ImGui::PushStyleColor(ImGuiCol_FrameBg, backgroundColor);
            ImGui::PushStyleColor(ImGuiCol_PlotHistogram, progressColor);
            
            ImGui::ProgressBar(
                std::clamp(progress / duration, 0.0f, 1.0f),
                ImVec2(bounds.width, bounds.height),
                ""
            );

            ImGui::PopStyleColor(2);
            ImGui::PopStyleVar();
    }
};