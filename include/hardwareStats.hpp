#include <windows.h>
#include <cstdint>
#include <pdh.h>
#include <pdhmsg.h>
#include <vector>
#include <algorithm>

class Ram {
private:
    uint64_t totalBytes;
    uint64_t usedBytes;
    int usedPercentage;

public:
    Ram() {
        totalBytes = 0;
        usedBytes = 0;
        usedPercentage = 0;
    }

    int getPercentage() {
        MEMORYSTATUSEX mem{};
        mem.dwLength = sizeof(mem);

        if (GlobalMemoryStatusEx(&mem)) {
            totalBytes = mem.ullTotalPhys;
            usedBytes  = mem.ullTotalPhys - mem.ullAvailPhys;
            if (totalBytes > 0) {
                usedPercentage = static_cast<int>(
                    (static_cast<double>(usedBytes) / static_cast<double>(totalBytes)) * 100.0
                );
            }
        }

        return usedPercentage;
    }
};

class Cpu {
private:
    bool hasPrevious;
    uint64_t previousIdle;
    uint64_t previousKernel;
    uint64_t previousUser;

    uint64_t fileTimeToUint64(const FILETIME& fileTime) {
        return (static_cast<uint64_t>(fileTime.dwHighDateTime) << 32) | fileTime.dwLowDateTime;
    }

public:
    Cpu() {
        hasPrevious = false;
        previousIdle = 0;
        previousKernel = 0;
        previousUser = 0;
    }

    int getPercentage() {
        FILETIME idleFt{}, kernelFt{}, userFt{};
        if (!GetSystemTimes(&idleFt, &kernelFt, &userFt)) {
            return 0;
        }

        uint64_t idle   = fileTimeToUint64(idleFt);
        uint64_t kernel = fileTimeToUint64(kernelFt);
        uint64_t user   = fileTimeToUint64(userFt);

        if (!hasPrevious) {
            previousIdle = idle;
            previousKernel = kernel;
            previousUser = user;
            hasPrevious = true;
            return 0;
        }

        uint64_t idleDelta   = idle - previousIdle;
        uint64_t kernelDelta = kernel - previousKernel;
        uint64_t userDelta   = user - previousUser;

        previousIdle = idle;
        previousKernel = kernel;
        previousUser = user;

        // Note: GetSystemTimes includes idle time inside kernel time
        uint64_t totalSys = kernelDelta + userDelta;
        if (totalSys == 0) return 0;

        uint64_t busySys;
        if(totalSys > idleDelta) {
            busySys = totalSys - idleDelta;
        }
        else {
            busySys = 0;
        }

        double percentage = (static_cast<double>(busySys) / static_cast<double>(totalSys)) * 100.0;
        return static_cast<int>(std::clamp(percentage, 0.0, 100.0));
    }
};


class Gpu {
private:
    PDH_HQUERY query;
    PDH_HCOUNTER counter;
    bool valid;

public:
    Gpu() {
        query = nullptr;
        counter = nullptr;
        valid = false;
        if (PdhOpenQueryW(nullptr, 0, &query) == ERROR_SUCCESS) {
            // Use English counter path so it works across Windows display languages
            if (PdhAddEnglishCounterW(query, L"\\GPU Engine(*)\\Utilization Percentage", 0, &counter) 
                == ERROR_SUCCESS) 
            {
                PdhCollectQueryData(query);
                valid = true;
            }
        }
    }

    ~Gpu() {
        if (query) {
            PdhCloseQuery(query);
        }
    }

    int getPercentage() {
        if (!valid) return 0;

        if (PdhCollectQueryData(query) != ERROR_SUCCESS) {
            return 0;
        }

        DWORD bufSize = 0;
        DWORD itemCount = 0;
        PDH_STATUS status = PdhGetFormattedCounterArrayW(
            counter,
            PDH_FMT_DOUBLE,
            &bufSize,
            &itemCount, 
            nullptr
        );
        if (status != PDH_MORE_DATA || bufSize == 0) {
            return 0;
        }

        std::vector<BYTE> buffer(bufSize);
        auto* items = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buffer.data());

        if (PdhGetFormattedCounterArrayW(counter, PDH_FMT_DOUBLE, &bufSize, &itemCount, items)
            != ERROR_SUCCESS) {
            return 0;
        }

        // Sum across active engine instances; clamp to 100% for a clean gauge value
        double total = 0;
        for (DWORD i = 0; i < itemCount; ++i) {
            if (items[i].FmtValue.CStatus == ERROR_SUCCESS) {
                total += items[i].FmtValue.doubleValue;
            }
        }

        return static_cast<int>(static_cast<int>(std::clamp(total, 0.0, 100.0)));
    }
};
