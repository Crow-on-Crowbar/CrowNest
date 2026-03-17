#include "InjectionEngine.h"

bool InjectionEngine::Inject(DWORD processId, std::string dllPath)
{
	HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);

	LPVOID pMemory = VirtualAllocEx(hProcess, NULL, dllPath.size(), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);

	WriteProcessMemory(hProcess, pMemory, dllPath.c_str(), dllPath.size(), NULL);

	HMODULE hKernel = GetModuleHandleA("kernel32.dll");
	FARPROC pLoadLibrary = GetProcAddress(hKernel, "LoadLibraryA");
	CreateRemoteThread(hProcess, NULL, 0, (LPTHREAD_START_ROUTINE)pLoadLibrary, pMemory, 0, NULL);

	CloseHandle(hProcess);

	return true;
}
