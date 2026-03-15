#pragma once

#include <iostream>
#include <vector>

class ProcessWatcher
{
public:
	std::vector<std::string> GetProcessList();
	bool IsProcessRunning(std::string processName);
};