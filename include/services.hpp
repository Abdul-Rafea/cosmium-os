#include <windows.h>
#include <winsvc.h>
#include <iostream>
#include <string>
#include <vector>

#include "../imgui/imgui.h"
#include "globals.h"

// UI components
#include "ui/rectangleC.hpp"
#include "ui/text.hpp"

class Service {
private:
    std::wstring name;
    std::string state;
    std::string startType;

    RectangleC container;
    Text nameText;
    Text stateText;
    Text startTypeText;

public:
    // Set/Get methods
    void setName(std::wstring name) {
        this->name = name;
    }

    void setState(DWORD state) {
        switch (state) {
            case SERVICE_RUNNING:
                this->state = "Running";
                break;
            case SERVICE_STOPPED:
                this->state = "Stopped";
                break;
            case SERVICE_START_PENDING:
                this->state = "Start Pending";
                break;
            case SERVICE_STOP_PENDING:
                this->state = "Stop Pending";
                break;
            case SERVICE_PAUSED:
                this->state = "Paused";
                break;
            case SERVICE_PAUSE_PENDING:
                this->state = "Pause Pending";
                break;
            case SERVICE_CONTINUE_PENDING:
                this->state = "Continue Pending";
                break;
            default:
                "Unknown";
        }
    }

    void setStartType(SC_HANDLE hScm) {
        SC_HANDLE hService = OpenServiceW(hScm, name.c_str(), SERVICE_QUERY_CONFIG);
        if (!hService) {
            startType =  "Unknown";
        }

        DWORD bytesNeeded = 0;
        QueryServiceConfigW(hService, nullptr, 0, &bytesNeeded);
        if (GetLastError() != ERROR_INSUFFICIENT_BUFFER || bytesNeeded == 0) {
            CloseServiceHandle(hService);
            startType = "Unknown";
        }

        std::vector<BYTE> buf(bytesNeeded);
        auto* cfg = reinterpret_cast<LPQUERY_SERVICE_CONFIGW>(buf.data());

        if (QueryServiceConfigW(hService, cfg, bytesNeeded, &bytesNeeded)) {
            switch (cfg->dwStartType) {
            case SERVICE_AUTO_START:
                this->startType = "Automatic";
                break;
            case SERVICE_DEMAND_START:
                this->startType = "Manual";
                break;
            case SERVICE_DISABLED:
                this->startType = "Disabled";
                break;
            case SERVICE_BOOT_START:
                this->startType = "Boot";
                break;
            case SERVICE_SYSTEM_START:
                this->startType = "System";
                break;
            default:
                "Unknown";
        }
        }

        CloseServiceHandle(hService);
    }

    void setContainerAndText(const Bounds& bounds, float rounding) {
        container.setBounds(bounds);
        container.setRounding(rounding);
        container.setColor(COLOR_DARK_GRAY);

        nameText.setXY(bounds.x + 20, bounds.y + 20);
        nameText.setText(std::string(name.begin(), name.end()));
        nameText.setColor(COLOR_WHITE);
        nameText.setFont(fonts.px30);

        stateText.setXY(bounds.x + 20, bounds.y + 50);
        stateText.setText("Status: " + state);
        stateText.setColor(COLOR_WHITE);
        stateText.setFont(fonts.px20);

        startTypeText.setXY(bounds.x + 50, bounds.x + 50);
        startTypeText.setText("Startup: " + startType);
        startTypeText.setColor(COLOR_WHITE);
        startTypeText.setFont(fonts.px20);
    }

    // Methods
    void draw() {
        container.draw();
        nameText.draw();
        stateText.draw();
        startTypeText.draw();
    }
};

// Functions
std::vector<Service> getAllServices() {
    std::vector<Service> services;

    SC_HANDLE handle = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_ENUMERATE_SERVICE);
    if (!handle) {
        return services;
    }

    DWORD bytesNeeded = 0;
    DWORD servicesReturned = 0;
    DWORD resumeHandle = 0;

    // Get required buffer size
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
            Service service;
            
            if(entries[i].lpServiceName) {
                service.setName(entries[i].lpServiceName);
            }
            else {
                service.setName(L"");
            }

            service.setState(entries[i].ServiceStatusProcess.dwCurrentState);
            service.setStartType(handle);

            services.push_back(service);
        }
    }

    CloseServiceHandle(handle);
    return services;
}