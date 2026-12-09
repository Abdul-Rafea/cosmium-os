#include <windows.h>
#include <wrl/client.h>
#include <d3d11.h>

#include "../../imgui/imgui.h"
#include "../globals.h"
#include "../util.hpp"

class Png {
private:
    Bounds bounds;
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> png;

public:
    Png(std::wstring path, const Bounds& bounds) {
        LoadPngTexture(path.c_str(), &png, nullptr, nullptr);
        this->bounds.width = bounds.width;
        this->bounds.height = bounds.height;
        this->bounds.x = bounds.x;
        this->bounds.y = bounds.y;
    }

    void draw() {
        ImGui::SetCursorPos(ImVec2(bounds.x, bounds.y));
        ImGui::Image((ImTextureID)png.Get(), ImVec2(bounds.width, bounds.height));
    }

    void release() {
        png.Reset();
    }
};