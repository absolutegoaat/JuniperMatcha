#include "init.h"
#include "debug.h"
#include "wrappers/telegramwrapper.h"
#include "config/telegram.h"

#include <iostream>
#include <Windows.h>
#include <Geode/utils/web.hpp>
#include <string>
#include <Geode/Geode.hpp>

namespace juni {
	void init() {
		Debug::Initialize();

		sendTestMsg();

		Debug::Log("Juni initialized");
		geode::log::error("Please put this into string and report it: 0x6675636B796F75696E73657274");
	}

	void sendTestMsg() {
		std::string res = Telegram::SendMessageT("testing");
		Debug::Log("[Telegram] SendMessageT response: " + res);
	}
}