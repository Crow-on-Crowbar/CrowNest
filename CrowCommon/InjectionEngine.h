#pragma once
#include <windows.h>
#include <string>
#include <set>

class InjectionEngine
{
public:
	bool Inject(DWORD processId, std::string dllPath);
private:
	std::set<DWORD> injectedProcesses;
};