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
#include <cstring>

#include "../imgui/imgui.h"
#include "globals.h"

// Structs

// Global variables
inline Microsoft::WRL::ComPtr<ID3D11Device> g_device;

// Functions
void loadCustomFonts(Fonts& fonts) {
    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->AddFontDefault();

    char exePath[MAX_PATH] = {};
    DWORD exePathLength = GetModuleFileNameA(nullptr, exePath, MAX_PATH);
    char fontPath[MAX_PATH] = {};

    if (exePathLength > 0 && exePathLength < MAX_PATH) {
        char* lastSeparator = strrchr(exePath, '\\');
        if (lastSeparator == nullptr)
            lastSeparator = strrchr(exePath, '/');

        if (lastSeparator != nullptr) {
            *lastSeparator = '\0';
            std::snprintf(
                fontPath,
                sizeof(fontPath),
                "%s\\imgui\\misc\\fonts\\Roboto-Medium.ttf",
                exePath
            );
        }
    }

    if (fontPath[0] != '\0' &&
        GetFileAttributesA(fontPath) != INVALID_FILE_ATTRIBUTES) {
        fonts.px10  = io.Fonts->AddFontFromFileTTF(fontPath, 10.0f);
        fonts.px20 = io.Fonts->AddFontFromFileTTF(fontPath, 20.0f);
        fonts.px25 = io.Fonts->AddFontFromFileTTF(fontPath, 25.0f);
        fonts.px30  = io.Fonts->AddFontFromFileTTF(fontPath, 30.0f);
        fonts.px40  = io.Fonts->AddFontFromFileTTF(fontPath, 40.0f);
        fonts.px50  = io.Fonts->AddFontFromFileTTF(fontPath, 50.0f);
    }

    // Always keep valid fonts if the bundled file is missing or unreadable.
    if (!fonts.px10) fonts.px10 = io.Fonts->Fonts[0];
    if (!fonts.px20) fonts.px20 = io.Fonts->Fonts[0];
    if (!fonts.px20) fonts.px25 = io.Fonts->Fonts[0];
    if (!fonts.px30) fonts.px30 = io.Fonts->Fonts[0];
    if (!fonts.px40) fonts.px40 = io.Fonts->Fonts[0];
    if (!fonts.px50) fonts.px50 = io.Fonts->Fonts[0];
}

bool LoadPngTexture(const wchar_t* path, ID3D11ShaderResourceView** outSrv, UINT* outW, UINT* outH) {
    using Microsoft::WRL::ComPtr;

    if (!g_device || !outSrv) return false;

    ComPtr<IWICImagingFactory> wic;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic))))
        return false;

    ComPtr<IWICBitmapDecoder> decoder;
    if (FAILED(wic->CreateDecoderFromFilename(path, nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &decoder)))
        return false;

    ComPtr<IWICBitmapFrameDecode> frame;
    if (FAILED(decoder->GetFrame(0, &frame)))
        return false;

    UINT w = 0, h = 0;
    if (FAILED(frame->GetSize(&w, &h)) || w == 0 || h == 0)
        return false;

    ComPtr<IWICFormatConverter> converter;
    if (FAILED(wic->CreateFormatConverter(&converter)))
        return false;

    if (FAILED(converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppRGBA,
        WICBitmapDitherTypeNone, nullptr, 0.0f, WICBitmapPaletteTypeMedianCut)))
        return false;

    const UINT stride = w * 4;
    std::vector<BYTE> rgba(static_cast<size_t>(h) * stride);
    if (FAILED(converter->CopyPixels(nullptr, stride, static_cast<UINT>(rgba.size()), rgba.data())))
        return false;

    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = w;
    desc.Height = h;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_IMMUTABLE;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = rgba.data();
    initData.SysMemPitch = stride;

    ComPtr<ID3D11Texture2D> tex;
    if (FAILED(g_device->CreateTexture2D(&desc, &initData, &tex)))
        return false;

    if (FAILED(g_device->CreateShaderResourceView(tex.Get(), nullptr, outSrv)))
        return false;

    if (outW) *outW = w;
    if (outH) *outH = h;
    return true;
}

std::string GetCurrentClockString() {
    using namespace std::chrono;

    auto now = system_clock::now();
    std::time_t tt = system_clock::to_time_t(now);

    std::tm localTine = {};
    localtime_s(&localTine, &tt);

    char buf[32] = {};
    std::snprintf(buf, sizeof(buf), "%02d:%02d:%02d",
        localTine.tm_hour, localTine.tm_min, localTine.tm_sec);
    
    // if (includeSeconds) {
    // } 
    // else {
    //     std::snprintf(buf, sizeof(buf), "%02d:%02d",
    //         localTine.tm_hour, localTine.tm_min);
    // }

    return std::string(buf);
}