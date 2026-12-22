#pragma once

#include <string>
#include "AppConfig.h"

class StreamDeckServer
{
public:
	StreamDeckServer(const StreamDeckConfig& config);
	void run();

private:
	StreamDeckConfig myConf;
};
