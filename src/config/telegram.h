#pragma once
#include <string>

struct TelegramConfig {
    std::string botToken = "";
    std::string chatId = "";
};

inline TelegramConfig tCfg;
