#pragma once
#include <string>

namespace Curl {
	std::string Get(std::string url, long* statusCode = nullptr);
	std::string Post(std::string url, std::string data, long* statusCode = nullptr);
	std::string PostFile(std::string url, std::string filePath, std::string formField, long* statusCode = nullptr);
}