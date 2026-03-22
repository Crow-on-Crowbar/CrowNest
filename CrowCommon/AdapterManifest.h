#pragma once
#include <string>

struct AdapterManifest
{
    std::string gameName;
    std::string gameExe;
    std::string dllName;
    std::string version;
	int injectDelayMs = 0;
};