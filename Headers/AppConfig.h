#pragma once

#include <string>
#include <vector>

struct BackgroungTriplet
{
	int id = 0;
	std::wstring wallpaper1;
	std::wstring wallpaper2;
	std::wstring wallpaper3;
};

struct WallpaperConfig
{
	std::vector<BackgroungTriplet> backgrounds;
	std::wstring defaultWallpaperPath;
	int display1 = 0;
	int display2 = 0;
	int display3 = 0;
};

struct StreamDeckAction
{
	std::string id;
	std::string actionToPerfomPress;
	std::string argPress;
	std::string actionToPerfomHold;
	std::string argHold;
};

struct StreamDeckConfig
{
	std::vector<StreamDeckAction> buttonsAction;
};

class AppConfig
{
public:
	bool LoadFromFile(const std::string& path);

	WallpaperConfig wallpaperConfig;
	StreamDeckConfig streamDeckConfig;
};
