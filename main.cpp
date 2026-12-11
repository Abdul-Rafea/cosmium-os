#include <windows.h>
#include <d3d11.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <vector>
#include <chrono>
#include <algorithm>

#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_win32.h"
#include "imgui/backends/imgui_impl_dx11.h"

#include "include/debugConsole.hpp"
#include "include/globals.h"
#include "include/util.hpp"
#include "include/settings/settings.hpp"
#include "include/childTerminal.hpp"
#include "include/services.hpp"

// componnets
#include "include/hardwareStats.hpp" 
#include "include/timer.hpp"
#include "include/terminal.hpp"

// UI elments
#include "include/ui/png.hpp"
#include "include/ui/ProgressBar.hpp"
#include "include/ui/button.hpp"
#include "include/ui/text.hpp"
#include "include/ui/rectangleC.hpp"

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "windowscodecs.lib")

using Microsoft::WRL::ComPtr;

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(
    HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

// DirectX 11 state
static ComPtr<ID3D11DeviceContext> g_context;
static ComPtr<IDXGISwapChain> g_swapChain;
static ComPtr<ID3D11RenderTargetView> g_rtv;

// Logo texture state

// Function prototypes
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void InitImGui(HWND hwnd);
void CreateRenderTarget();
void CleanupRenderTarget();
bool InitDX11(HWND hwnd);
void ShutdownImGui();

// Main function
int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int) {
    // Open debug console
    // openDebugConsole();

    std::vector<Service> services;
    try {      
        // Get services
        services = getAllServices();
    }
    catch(const std::exception& e) {
        std::cerr << "ERROR: " << e.what() << std::endl;
    }


    //Initializing COM
    HRESULT comResult = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(comResult) && comResult != RPC_E_CHANGED_MODE) {
        return 0;
    }

    const wchar_t CLASS_NAME[] = L"CosmiumShellClass";

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_CLASSDC;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(static_cast<ULONG_PTR>(32512)));
    wc.lpszClassName = CLASS_NAME;

    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"CosmiumOS",
        WS_POPUP | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, 1280, 720,
        nullptr, nullptr, hInstance, nullptr
    );

    if (!hwnd) {
        if (SUCCEEDED(comResult)) CoUninitialize();
        return 0;
    }

    if (!InitDX11(hwnd)) {
        if (SUCCEEDED(comResult)) CoUninitialize();
        return 0;
    }

    InitImGui(hwnd);
    

    ShowWindow(hwnd, SW_MAXIMIZE);

    // Screen bounds
    RECT clientRect = {};
    if (!GetClientRect(hwnd, &clientRect)) {
        ShutdownImGui();
        CleanupRenderTarget();
        g_swapChain.Reset();
        g_context.Reset();
        g_device.Reset();
        UnregisterClassW(CLASS_NAME, hInstance);
        if (SUCCEEDED(comResult)) CoUninitialize();
        closeDebugConsole();
        return 1;
    }

    float screenWidth = static_cast<float>(clientRect.right - clientRect.left);
    float screenHeight = static_cast<float>(clientRect.bottom - clientRect.top);
    float screenCenterX = screenWidth * 0.5;
    float screenCenterY = screenHeight * 0.5;

    // Loading screen components
    bool isLoadingScreenActive = true;
    Png logo(
        {250, 250, screenCenterX - 125, 100},
        L"assets/CosmiumOS-Logo.png"
    );

    ProgressBar progressBar(
        {500, 10, screenCenterX - 250, screenHeight - 110},
        5,
        COLOR_DARK_GRAY,
        COLOR_CRIMSON,
        3.0f
    );

    // Dashboard componnets
    bool isDashboardActive = true;
    bool isServicesAvtive = false;
    PngButton servicesButton(
        {30, 30, 20, 100},
        L"assets/fileCog.png",
        COLOR_TRANSPARENT,
        COLOR_DARK_GRAY,
        COLOR_CRIMSON,
        [&isDashboardActive, &isServicesAvtive]() {
            isDashboardActive = false;
            isServicesAvtive = true;
        },
        20.0f,
        10.0f
    );
    RectangleC sideBarSeperation(
        {2, screenHeight - 100, 68, 90},
        COLOR_WHITE,
        0.0f
    );

    Timer dashboardTimer(1.0f);
    Cpu cpu;
    Text cpuText(
        80.0f, 10.0f,
        "CPU " + std::to_string(cpu.getPercentage()) + "%",
        COLOR_WHITE,
        fonts.px25
    );
    Gpu gpu;
    Text gpuText(
        80.0f, 35.0f,
        "GPU " + std::to_string(gpu.getPercentage()) + "%",
        COLOR_WHITE,
        fonts.px25
    );
    Ram ram;    
    Text ramText(
        80.0f, 60.0f,
        "RAM " + std::to_string(ram.getPercentage()) + "%",
        COLOR_WHITE,
        fonts.px25
    );

    Terminal terminal(
        {screenWidth - 80, screenHeight - 110, 80, 90},
        10.0f,
        COLOR_DARK_GRAY
    );

    bool running = true;
    while (running) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0U, 0U, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
            if (msg.message == WM_QUIT) running = false;
        }
        if (!running) break;

        // Start ImGui frame
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        // Build UI
        const ImGuiViewport* vp = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(vp->Pos);
        ImGui::SetNextWindowSize(vp->Size);

        ImGuiWindowFlags hostFlags =
            ImGuiWindowFlags_NoDecoration |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoSavedSettings |
            ImGuiWindowFlags_NoBackground;

        ImGui::Begin("##SplashHost", nullptr, hostFlags);

        // Draw loading screen
        if(isLoadingScreenActive && 
            (progressBar.progress <= progressBar.duration))
        {
            logo.draw();
            progressBar.draw();
            progressBar.updateProgress(ImGui::GetIO().DeltaTime);
        }
        else if (isLoadingScreenActive) {
            isLoadingScreenActive = false;
            isDashboardActive = true;
        }
        
        // Draw dahboard
        if(isDashboardActive) {
            // Side bar
            servicesButton.draw();
            sideBarSeperation.draw();

            // Hardware Stats
            if(dashboardTimer.update(ImGui::GetIO().DeltaTime)) {
                ramText.text = "RAM " + std::to_string(ram.getPercentage()) + "%";
                cpuText.text = "CPU " + std::to_string(cpu.getPercentage()) + "%";
                gpuText.text = "GPU " + std::to_string(gpu.getPercentage()) + "%";
            }

            ramText.draw();
            cpuText.draw();
            gpuText.draw();

            // Terminal
            terminal.draw();
        }

        // Draw Services

        ImGui::End();

        // Render DX11 + ImGui
        ImGui::Render();

        if (g_rtv) {
            ID3D11RenderTargetView* rtv = g_rtv.Get();
            g_context->OMSetRenderTargets(1, &rtv, nullptr);
            g_context->ClearRenderTargetView(rtv, COLOR_Black);
            ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        }

        g_swapChain->Present(1, 0);
    }

    // Cleanup in reverse order
    logo.release();
    ShutdownImGui();
    CleanupRenderTarget();
    g_swapChain.Reset();
    g_context.Reset();
    g_device.Reset();

    UnregisterClassW(CLASS_NAME, hInstance);
    if (SUCCEEDED(comResult)) {
        CoUninitialize();
    }

    closeDebugConsole();
    return 0;
}

// Function Definitions
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(hwnd, uMsg, wParam, lParam))
        return true;

    switch (uMsg) {
        case WM_SIZE:
            if (g_device && wParam != SIZE_MINIMIZED) {
                CleanupRenderTarget();
                g_swapChain->ResizeBuffers(0, LOWORD(lParam), HIWORD(lParam), DXGI_FORMAT_UNKNOWN, 0);
                CreateRenderTarget();
            }
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProcW(hwnd, uMsg, wParam, lParam);
    }
}

void InitImGui(HWND hwnd) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.IniFilename = nullptr; // Don't write imgui.ini to disk

    ImGui::StyleColorsDark();

    loadCustomFonts(fonts);

    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX11_Init(g_device.Get(), g_context.Get());
}

void CreateRenderTarget() {
    if (!g_swapChain || !g_device) return;
    ComPtr<ID3D11Texture2D> backBuffer;
    if (SUCCEEDED(g_swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer)))) {
        g_device->CreateRenderTargetView(backBuffer.Get(), nullptr, &g_rtv);
    }
}

void CleanupRenderTarget() {
    g_rtv.Reset();
}

bool InitDX11(HWND hwnd) {
    DXGI_SWAP_CHAIN_DESC sd = {};
    sd.BufferCount = 2;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hwnd;
    sd.SampleDesc.Count = 1;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL levels[] = { D3D_FEATURE_LEVEL_11_0 };

    HRESULT hr = D3D11CreateDeviceAndSwapChain(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
        levels, 1, D3D11_SDK_VERSION, &sd,
        &g_swapChain, &g_device, &featureLevel, &g_context
    );
    if (FAILED(hr)) return false;

    CreateRenderTarget();
    return true;
}

void ShutdownImGui() {
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
}
