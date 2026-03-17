#pragma once
#include <windows.h>
#include <string>
class InjectionEngine
{
public:
	bool Inject(DWORD processId, std::string dllPath);
};