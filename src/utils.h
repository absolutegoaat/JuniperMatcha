#include <windows.h>
#include <string>
#include <iostream>
#include <Shlobj.h>
#include <filesystem>

#pragma comment(lib, "Shell32.lib")
namespace fs = std::filesystem;

namespace utils {
    fs::path GetExePath() {
        wchar_t path[MAX_PATH];
        GetModuleFileNameW(NULL, path, MAX_PATH);
        return fs::path(path);
    }

    std::string escText(const std::string& text)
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
}