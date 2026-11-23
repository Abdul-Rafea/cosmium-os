#pragma once

#include <windows.h>
#include <d3d11.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <vector>
#include <chrono>
#include <ctime>
#include <cstdio>
#include <string>

#include "../imgui/imgui.h"

// Structures
struct AppFonts {
    ImFont* small = nullptr; // 10px
    ImFont* medium   = nullptr; // 20px
    ImFont* large   = nullptr; // 30px
    ImFont* xLarge   = nullptr; // 40px
    ImFont* xxLarge   = nullptr; // 50px
};

// Global variables
inline AppFonts fonts;
inline Microsoft::WRL::ComPtr<ID3D11Device> g_device;

// Functions
void loadCustomFonts();
bool LoadPngTexture(
    const wchar_t* path,
    ID3D11ShaderResourceView** outSrv,
    UINT* outW,
    UINT* outH
);
std::string GetCurrentClockString();
