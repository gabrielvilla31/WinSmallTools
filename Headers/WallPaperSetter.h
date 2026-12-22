#pragma once

#include <shobjidl.h>
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <thread>
#include <wtsapi32.h>
#include <tlhelp32.h>
#include "AppConfig.h"

class WallPaperSetter
{
public:
	WallPaperSetter(const WallpaperConfig& config);

	int RunWallPaperSetter();

	WallpaperConfig myConf;
};

