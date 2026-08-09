#include "curlwrapper.h"
#include <curl/curl.h>
#include "../debug.h"
#include "../config/telegram.h"

namespace Telegram {
	TelegramConfig tCfg;

    std::string UrlEncode(const std::string& str) {
        CURL* curl = curl_easy_init();
        if (!curl) return str;
        char* encoded = curl_easy_escape(curl, str.c_str(), (int)str.size());
        std::string result = encoded ? encoded : str;
        curl_free(encoded);
        curl_easy_cleanup(curl);
        return result;
    }

    std::string SendMessageT(
        const std::string& message,
        const std::string& parseMode = "MarkdownV2"
    ) 
    {
        std::string url = "https://api.telegram.org/bot" + tCfg.botToken + "/sendMessage";
        std::string data = "chat_id=" + UrlEncode(tCfg.chatId) + "&text=" + UrlEncode(message);

        Debug::Log("[Telegram] Parse mode: " + parseMode);

        if (!parseMode.empty()) data += "&parse_mode=" + UrlEncode(parseMode);
        return Curl::Post(url, data);
    }

    std::string PostFile(
        const std::string& filePath,
        const std::string& formField = "document"
    ) 
    {
        std::string url = "https://api.telegram.org/bot" + tCfg.botToken + "/sendDocument?chat_id=" + tCfg.chatId;

        return Curl::PostFile(url, filePath, formField);
    }
}