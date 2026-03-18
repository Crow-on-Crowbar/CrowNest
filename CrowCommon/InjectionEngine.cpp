#include "InjectionEngine.h"

bool InjectionEngine::Inject(DWORD processId, std::string dllPath)
{
	HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);
	if (hProcess == NULL) return false;

	LPVOID pMemory = VirtualAllocEx(hProcess, NULL, dllPath.size(), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	if (pMemory == NULL) {
		CloseHandle(hProcess);
		return false;
	}

	WriteProcessMemory(hProcess, pMemory, dllPath.c_str(), dllPath.size(), NULL);

	HMODULE hKernel = GetModuleHandleA("kernel32.dll");
	FARPROC pLoadLibrary = GetProcAddress(hKernel, "LoadLibraryA");
	CreateRemoteThread(hProcess, NULL, 0, (LPTHREAD_START_ROUTINE)pLoadLibrary, pMemory, 0, NULL);

	CloseHandle(hProcess);

	return true;
}


