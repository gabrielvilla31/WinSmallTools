#pragma once

#include <string>

class StreamDeckServer
{
public:
	StreamDeckServer() = default;
	void run(const std::string& configFilePath);
};
