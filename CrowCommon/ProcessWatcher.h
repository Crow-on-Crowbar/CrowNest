#pragma once

#include <string>
#include <vector>
#include <windows.h>

class ProcessWatcher
{
public:
	std::vector<std::string> GetProcessList();
	bool IsProcessRunning(std::string processName);
	DWORD GetProcessId(const std::string& processName);

};