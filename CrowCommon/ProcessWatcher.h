#pragma once

#include <string>
#include <vector>

class ProcessWatcher
{
public:
	std::vector<std::string> GetProcessList();
	bool IsProcessRunning(std::string processName);
};