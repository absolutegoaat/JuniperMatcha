#pragma once
#include <string>

namespace Telegram {
    std::string SendMessageT(
        const std::string& message,
        const std::string& parseMode = "MarkdownV2"
    );

    std::string PostFile(
        const std::string& filePath,
        const std::string& formField = "document"
    );
}