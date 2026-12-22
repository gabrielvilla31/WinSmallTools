#include "AppConfig.h"

#include "tinyxml.h"
#include <windows.h>
#include <iostream>

namespace
{
	std::wstring toWide(const std::string& str)
	{
		int size = MultiByteToWideChar(
			CP_UTF8, 0,
			str.c_str(), -1,
			nullptr, 0
		);

		std::wstring result(size, L'\0');

		MultiByteToWideChar(
			CP_UTF8, 0,
			str.c_str(), -1,
			result.data(), size
		);

		return result;
	}

	bool parseIntAttribute(TiXmlElement* element, const char* attributeName, int& target)
	{
		const char* value = element ? element->Attribute(attributeName) : nullptr;
		if (!value)
		{
			return false;
		}

		try
		{
			target = std::stoi(value);
			return true;
		}
		catch (...)
		{
			return false;
		}
	}
}

bool AppConfig::LoadFromFile(const std::string& path)
{
	wallpaperConfig = WallpaperConfig{};
	streamDeckConfig = StreamDeckConfig{};

	TiXmlDocument xmlDoc(path.c_str());
	if (!xmlDoc.LoadFile())
	{
		std::cerr << "Failed to parse XML file: " << path << std::endl;
		std::cerr << "Error description: " << xmlDoc.ErrorDesc() << std::endl;
		return false;
	}

	TiXmlElement* rootElement = xmlDoc.RootElement();
	if (!rootElement)
	{
		std::cerr << "Missing root config element." << std::endl;
		return false;
	}

	TiXmlElement* wallpaperSetterElement = rootElement->FirstChildElement("wallpaperSetter");
	if (wallpaperSetterElement)
	{
		TiXmlElement* childDefault = wallpaperSetterElement->FirstChildElement("defaultWallpaperPath");
		if (childDefault)
		{
			const char* defaultPath = childDefault->Attribute("path");
			if (defaultPath)
			{
				wallpaperConfig.defaultWallpaperPath = toWide(defaultPath);
			}
		}

		TiXmlElement* childMonitor = wallpaperSetterElement->FirstChildElement("monitorDisplay");
		if (childMonitor)
		{
			if (!parseIntAttribute(childMonitor, "display1", wallpaperConfig.display1) ||
				!parseIntAttribute(childMonitor, "display2", wallpaperConfig.display2) ||
				!parseIntAttribute(childMonitor, "display3", wallpaperConfig.display3))
			{
				std::cerr << "Invalid display order in config." << std::endl;
			}
		}

		TiXmlElement* triplets = wallpaperSetterElement->FirstChildElement("backgroungTriplets");
		if (triplets)
		{
			const char* folderPathAttribute = triplets->Attribute("folderPath");
			std::string folderPath = folderPathAttribute ? folderPathAttribute : "";
			TiXmlElement* triplet = triplets->FirstChildElement("backgroungTriplet");

			while (triplet)
			{
				BackgroungTriplet tempTriplet{};
				const char* wallpaper1 = triplet->Attribute("wallpaper1");
				const char* wallpaper2 = triplet->Attribute("wallpaper2");
				const char* wallpaper3 = triplet->Attribute("wallpaper3");
				if (parseIntAttribute(triplet, "id", tempTriplet.id) && wallpaper1 && wallpaper2 && wallpaper3)
				{
					tempTriplet.wallpaper1 = toWide(folderPath + wallpaper1);
					tempTriplet.wallpaper2 = toWide(folderPath + wallpaper2);
					tempTriplet.wallpaper3 = toWide(folderPath + wallpaper3);
					wallpaperConfig.backgrounds.push_back(tempTriplet);
				}
				triplet = triplet->NextSiblingElement();
			}
		}
	}
	else
	{
		std::cerr << "Missing wallpaperSetter section in config." << std::endl;
	}

	TiXmlElement* streamDeckServerElement = rootElement->FirstChildElement("streamDeckServer");
	if (streamDeckServerElement)
	{
		TiXmlElement* node = streamDeckServerElement->FirstChildElement("node");
		while (node)
		{
			const char* id = node->Attribute("id");
			const char* actionPress = node->Attribute("actionPress");
			const char* argPress = node->Attribute("argPress");
			const char* actionHold = node->Attribute("actionHold");
			const char* argHold = node->Attribute("argHold");

			if (id && actionPress && argPress && actionHold && argHold)
			{
				StreamDeckAction action{};
				action.id = id;
				action.actionToPerfomPress = actionPress;
				action.argPress = argPress;
				action.actionToPerfomHold = actionHold;
				action.argHold = argHold;
				streamDeckConfig.buttonsAction.push_back(action);
			}

			node = node->NextSiblingElement();
		}
	}
	else
	{
		std::cerr << "Missing streamDeckServer section in config." << std::endl;
	}

	return true;
}
