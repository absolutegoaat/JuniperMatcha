#include <curl/curl.h>
#include <string>
#include "curlwrapper.h"
#include "../debug.h"

static size_t WriteCallback(char* ptr, size_t size, size_t nmemb, void* userdata) {
	static_cast<std::string*>(userdata)->append(ptr, size * nmemb);
	return size * nmemb;
}

namespace Curl {
	std::string Get(std::string url, long* statusCode) {
		CURL* curl = curl_easy_init();
		if (!curl) return "Failed to initialize CURL";
		std::string response;

		curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
		CURLcode res = curl_easy_perform(curl);
		if (statusCode)
			curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, statusCode);

		curl_easy_cleanup(curl);
		if (res != CURLE_OK)
			Debug::LogError("CURL error: " + std::string(curl_easy_strerror(res)));

		return response;
	}

	std::string Post(std::string url, std::string data, long* statusCode) {
		CURL* curl = curl_easy_init();
		if (!curl) {
			return "Failed to initialize CURL";
		}
		std::string response;

		curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
		curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data.c_str());
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

		CURLcode res = curl_easy_perform(curl);
		if (statusCode)
			curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, statusCode);

		curl_easy_cleanup(curl);
		Debug::Log(
			statusCode
			? "[CURL] [METHOD: POST] Status Code: " + std::to_string(*statusCode)
			: "[CURL] [METHOD: POST] Successful Request"
		);

		if (res != CURLE_OK) {
			Debug::LogError("CURL error: " + std::string(curl_easy_strerror(res)));
			return "CURL error: " + std::string(curl_easy_strerror(res));
		}

		return response;
	}

	std::string PostFile(std::string url, std::string filePath, std::string formField, long* statusCode) {
		CURL* curl = curl_easy_init();
		if (!curl) return "Failed to initialize CURL";
		std::string response;

		curl_mime* mime = curl_mime_init(curl);
		curl_mimepart* part = curl_mime_addpart(mime);
		curl_mime_name(part, formField.c_str());
		curl_mime_filedata(part, filePath.c_str());

		curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
		curl_easy_setopt(curl, CURLOPT_MIMEPOST, mime);
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

		CURLcode res = curl_easy_perform(curl);
		if (statusCode)
			curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, statusCode);

		curl_mime_free(mime);
		curl_easy_cleanup(curl);

		if (res != CURLE_OK)
			Debug::LogError("CURL error: " + std::string(curl_easy_strerror(res)));

		return response;
	}
}