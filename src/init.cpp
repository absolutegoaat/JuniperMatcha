#include "init.h"
#include "debug.h"

#include <iostream>
#include <Windows.h>

namespace juni {
	void init() {
		Debug::Initialize();
		Debug::Log("Juni initialized");
	}
}