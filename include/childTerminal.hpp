#include <windows.h>
#include <atomic>
#include <functional>
#include <mutex>
#include <regex>
#include <string>
#include <thread>
#include <vector>

class Cmd {
public:
    using OutputCallback = std::function<void(const std::string&)>;

private:
    short cols_;
    short rows_;
    HPCON hPC_ = nullptr;

    HANDLE hPipeInRead_ = nullptr;
    HANDLE hPipeInWrite_ = nullptr;
    HANDLE hPipeOutRead_ = nullptr;
    HANDLE hPipeOutWrite_ = nullptr;

    PROCESS_INFORMATION pi_{};
    std::atomic<bool> running_{ false };
    std::mutex writeMutex_;
    std::mutex outputMutex_;
    std::string outputBuffer_;
    std::thread readerThread_;
    OutputCallback onOutput_;

    void readLoop() {
        char buf[4096];
        DWORD bytesRead = 0;

        while (running_ && ReadFile(hPipeOutRead_, buf, sizeof(buf), &bytesRead, nullptr) && bytesRead > 0) {
            std::string chunk(buf, bytesRead);
            {
                std::lock_guard<std::mutex> lock(outputMutex_);
                outputBuffer_ += chunk;
            }
            if (onOutput_) {
                onOutput_(chunk);
            }
        }
        running_ = false;
    }

    void cleanupHandles() {
        if (hPipeInRead_)   { CloseHandle(hPipeInRead_);   hPipeInRead_ = nullptr; }
        if (hPipeInWrite_)  { CloseHandle(hPipeInWrite_);  hPipeInWrite_ = nullptr; }
        if (hPipeOutRead_)  { CloseHandle(hPipeOutRead_);  hPipeOutRead_ = nullptr; }
        if (hPipeOutWrite_) { CloseHandle(hPipeOutWrite_); hPipeOutWrite_ = nullptr; }
        if (hPC_)           { ClosePseudoConsole(hPC_);    hPC_ = nullptr; }
    }

public:
    explicit Cmd(short cols = 120, short rows = 30)
        : cols_(cols), rows_(rows) {}

    ~Cmd() {
        stop();
    }

    // Prevent dual processes
    Cmd(const Cmd&) = delete;
    Cmd& operator=(const Cmd&) = delete;

    // Start the child process attached to the Pseudo Console
    bool start(const std::string& commandLine = "cmd.exe", OutputCallback onOutput = nullptr) {
        if (running_) return false;

        onOutput_ = std::move(onOutput);

        if (!CreatePipe(&hPipeInRead_, &hPipeInWrite_, nullptr, 0)) {
            cleanupHandles();
            return false;
        }

        if (!CreatePipe(&hPipeOutRead_, &hPipeOutWrite_, nullptr, 0)) {
            cleanupHandles();
            return false;
        }

        HRESULT hr = CreatePseudoConsole({ cols_, rows_ }, hPipeInRead_, hPipeOutWrite_, 0, &hPC_);
        if (FAILED(hr)) {
            cleanupHandles();
            return false;
        }

        // ConPTY now owns duplicates of these two pipe ends
        CloseHandle(hPipeInRead_);
        hPipeInRead_ = nullptr;
        CloseHandle(hPipeOutWrite_);
        hPipeOutWrite_ = nullptr;

        SIZE_T attrSize = 0;
        InitializeProcThreadAttributeList(nullptr, 1, 0, &attrSize);

        std::vector<BYTE> attrBuf(attrSize);
        auto pAttrList = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attrBuf.data());

        if (!InitializeProcThreadAttributeList(pAttrList, 1, 0, &attrSize)) {
            cleanupHandles();
            return false;
        }

        if (!UpdateProcThreadAttribute(
                pAttrList,
                0,
                PROC_THREAD_ATTRIBUTE_PSEUDOCONSOLE,
                hPC_,
                sizeof(HPCON),
                nullptr,
                nullptr)) {
            DeleteProcThreadAttributeList(pAttrList);
            cleanupHandles();
            return false;
        }

        STARTUPINFOEXA siEx{};
        siEx.StartupInfo.cb = sizeof(STARTUPINFOEXA);
        siEx.lpAttributeList = pAttrList;

        std::string mutableCmd = commandLine;
        BOOL ok = CreateProcessA(
            nullptr,
            mutableCmd.data(),
            nullptr,
            nullptr,
            FALSE,
            EXTENDED_STARTUPINFO_PRESENT,
            nullptr,
            nullptr,
            &siEx.StartupInfo,
            &pi_
        );

        DeleteProcThreadAttributeList(pAttrList);

        if (!ok) {
            cleanupHandles();
            return false;
        }

        running_ = true;
        readerThread_ = std::thread(&Cmd::readLoop, this);
        return true;
    }

    // Send a command directly to the child process stdin
    bool sendCommand(const std::string& cmd) {
        std::lock_guard<std::mutex> lock(writeMutex_);
        if (!running_ || !hPipeInWrite_) return false;

        std::string payload = cmd + "\r\n";
        DWORD totalWritten = 0;
        const DWORD totalSize = static_cast<DWORD>(payload.size());

        while (totalWritten < totalSize) {
            DWORD written = 0;
            if (!WriteFile(
                    hPipeInWrite_,
                    payload.data() + totalWritten,
                    totalSize - totalWritten,
                    &written,
                    nullptr)) {
                return false;
            }
            totalWritten += written;
        }
        return true;
    }

    // Drain and return any newly received output (ANSI-stripped by default)
    std::string GetOutput(bool stripAnsi = true) {
        std::string raw;
        {
            std::lock_guard<std::mutex> lock(outputMutex_);
            if (outputBuffer_.empty()) return "";
            raw.swap(outputBuffer_);
        }
        return stripAnsi ? StripAnsi(raw) : raw;
    }

    void clearOutput() {
        std::lock_guard<std::mutex> lock(outputMutex_);
        outputBuffer_.clear();
    }

    // Check if the session and child process are still active
    bool isRunning() const {
        if (!running_ || !pi_.hProcess) return false;
        return WaitForSingleObject(pi_.hProcess, 0) == WAIT_TIMEOUT;
    }

    // Gracefully shut down the Pseudo Console and child process
    void stop() {
        if (!running_.exchange(false)) return;

        {
            std::lock_guard<std::mutex> lock(writeMutex_);
            if (hPipeInWrite_) {
                CloseHandle(hPipeInWrite_);
                hPipeInWrite_ = nullptr;
            }
        }

        if (hPC_) {
            ClosePseudoConsole(hPC_);
            hPC_ = nullptr;
        }

        if (pi_.hProcess) {
            WaitForSingleObject(pi_.hProcess, 3000);
            CloseHandle(pi_.hProcess);
            CloseHandle(pi_.hThread);
            pi_ = {};
        }

        if (hPipeOutRead_) {
            CloseHandle(hPipeOutRead_);
            hPipeOutRead_ = nullptr;
        }

        if (readerThread_.joinable()) {
            readerThread_.join();
        }
    }

    // Utility to strip VT100/ANSI escape codes for plain-text parsing
    static std::string StripAnsi(const std::string& text) {
        static const std::regex ansiRegex(R"(\x1B(?:[@-Z\\-_]|\[[0-?]*[ -/]*[@-~]|\][^\x07\x1B]*(?:\x07|\x1B\\)))");
        return std::regex_replace(text, ansiRegex, "");
    }
};