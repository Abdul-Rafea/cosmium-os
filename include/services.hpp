#include <windows.h>
#include <winsvc.h>
#include <iostream>
#include <string>
#include <vector>

#include "../imgui/imgui.h"
#include "globals.h"

struct ServiceInfo {
    std::wstring name;        // Internal service name (e.g., "wuauserv")
    std::wstring state;       // Running / Stopped / etc.
    std::wstring startType;   // Automatic / Manual / Disabled / etc.
};

namespace {
    std::wstring StateToString(DWORD state) {
        switch (state) {
            case SERVICE_RUNNING:          return L"Running";
            case SERVICE_STOPPED:          return L"Stopped";
            case SERVICE_START_PENDING:    return L"Start Pending";
            case SERVICE_STOP_PENDING:     return L"Stop Pending";
            case SERVICE_PAUSED:           return L"Paused";
            case SERVICE_PAUSE_PENDING:    return L"Pause Pending";
            case SERVICE_CONTINUE_PENDING: return L"Continue Pending";
            default:                       return L"Unknown";
        }
    }

    std::wstring StartTypeToString(DWORD startType) {
        switch (startType) {
            case SERVICE_AUTO_START:   return L"Automatic";
            case SERVICE_DEMAND_START: return L"Manual";
            case SERVICE_DISABLED:     return L"Disabled";
            case SERVICE_BOOT_START:   return L"Boot";
            case SERVICE_SYSTEM_START: return L"System";
            default:                   return L"Unknown";
        }
    }

    std::wstring GetServiceStartType(SC_HANDLE hScm, const std::wstring& serviceName) {
        SC_HANDLE hService = OpenServiceW(hScm, serviceName.c_str(), SERVICE_QUERY_CONFIG);
        if (!hService) {
            return L"Access Denied / Unknown";
        }

        DWORD bytesNeeded = 0;
        QueryServiceConfigW(hService, nullptr, 0, &bytesNeeded);
        if (GetLastError() != ERROR_INSUFFICIENT_BUFFER || bytesNeeded == 0) {
            CloseServiceHandle(hService);
            return L"Unknown";
        }

        std::vector<BYTE> buf(bytesNeeded);
        auto* cfg = reinterpret_cast<LPQUERY_SERVICE_CONFIGW>(buf.data());

        std::wstring result = L"Unknown";
        if (QueryServiceConfigW(hService, cfg, bytesNeeded, &bytesNeeded)) {
            result = StartTypeToString(cfg->dwStartType);
        }

        CloseServiceHandle(hService);
        return result;
    }
}

std::vector<ServiceInfo> getAllServices() {
    std::vector<ServiceInfo> services;

    SC_HANDLE handle = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_ENUMERATE_SERVICE);
    if (!handle) {
        return services;
    }

    DWORD bytesNeeded = 0;
    DWORD servicesReturned = 0;
    DWORD resumeHandle = 0;

    // Get required buffer size (returns false with ERROR_MORE_DATA)
    EnumServicesStatusExW(
        handle,
        SC_ENUM_PROCESS_INFO,
        SERVICE_WIN32,
        SERVICE_STATE_ALL,
        nullptr,
        0,
        &bytesNeeded,
        &servicesReturned,
        &resumeHandle,
        nullptr
    );

    if (GetLastError() != ERROR_MORE_DATA || bytesNeeded == 0) {
        CloseServiceHandle(handle);
        return services;
    }

    std::vector<BYTE> enumBuf(bytesNeeded);
    BOOL ok = EnumServicesStatusExW(
        handle,
        SC_ENUM_PROCESS_INFO,
        SERVICE_WIN32,
        SERVICE_STATE_ALL,
        enumBuf.data(),
        static_cast<DWORD>(enumBuf.size()),
        &bytesNeeded,
        &servicesReturned,
        &resumeHandle,
        nullptr
    );

    if (ok) {
        auto* entries = reinterpret_cast<LPENUM_SERVICE_STATUS_PROCESSW>(enumBuf.data());
        services.reserve(servicesReturned);

        for (DWORD i = 0; i < servicesReturned; i++) {
            ServiceInfo info;
            info.name = entries[i].lpServiceName ? entries[i].lpServiceName : L"";
            info.state = StateToString(entries[i].ServiceStatusProcess.dwCurrentState);
            info.startType = GetServiceStartType(handle, info.name);
            services.push_back(info);
        }
    }

    CloseServiceHandle(handle);
    return services;
}

void drawServicesSettings(bool& isActive) {
    // Button
    const float width = 150;
    const float height = 50;

    // Set button properties
    ImGui::SetCursorPos(ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, height * 0.5f);
    ImGui::PushStyleColor(ImGuiCol_Text, COLOR_WHITE);
    ImGui::PushFont(fonts.medium);
    if(isActive) {
        ImGui::PushStyleColor(ImGuiCol_Button, COLOR_CRIMSON);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, COLOR_CRIMSON);
    }
    else {
        ImGui::PushStyleColor(ImGuiCol_Button, COLOR_DARK_GRAY);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, COLOR_DARK_GRAY);
    }

    // Draw button and handle click
    if (ImGui::Button("Services", ImVec2(width, height))) {
        if(isActive) {
            isActive = false;
        }
        else {
            isActive = true;
        }
    }

    // draw rect
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    drawList->AddRectFilled(
        ImVec2(0, 0),
        ImVec2(0, 0),
        asdasdadasd
    );

    // Reset properties
    ImGui::PopFont();
    ImGui::PopStyleColor(3);
    ImGui::PopStyleVar(1);

}