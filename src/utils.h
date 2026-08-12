#include <windows.h>
#include <string>
#include <iostream>
#include <Shlobj.h>
#include <filesystem>

#pragma comment(lib, "Shell32.lib")
namespace fs = std::filesystem;

namespace utils {
    inline fs::path GetExePath() {
        wchar_t path[MAX_PATH];
        GetModuleFileNameW(NULL, path, MAX_PATH);
        return fs::path(path);
    }

    inline std::string escText(const std::string& text)
    {
        std::string result;
        result.reserve(text.size() * 2);

        const std::string specialChars = "_*[]()~`>#+-=|{}.!";

        for (char c : text)
        {
            if (specialChars.find(c) != std::string::npos)
                result += '\\';

            result += c;
        }

        return result;
    }

    inline std::wstring WindowsComputerName() {
        wchar_t buffer[MAX_COMPUTERNAME_LENGTH + 1];
        DWORD size = sizeof(buffer) / sizeof(buffer[0]);

        if (GetComputerNameW(buffer, &size)) {
            return std::wstring(buffer);
        }

        return L"Unknown";
    }

    inline std::string WideToStr(const wchar_t* wide) {
        if (!wide || !*wide) return "";
        int size = WideCharToMultiByte(CP_UTF8, 0, wide, -1, nullptr, 0, nullptr, nullptr);
        if (size <= 0) return "";
        std::string result(static_cast<size_t>(size - 1), '\0');
        WideCharToMultiByte(CP_UTF8, 0, wide, -1, result.data(), size, nullptr, nullptr);
        return result;
    }
}