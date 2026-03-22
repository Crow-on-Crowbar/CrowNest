#include "InjectionEngine.h"
#include "Logger.h"

bool InjectionEngine::Inject(DWORD processId, std::string dllPath)
{
	Logger logger;
	DWORD err = 0;

	if (injectedProcesses.find(processId) != injectedProcesses.end()) {
		logger.Warn("Process " + std::to_string(processId) + " has already been injected.");
		return false;
	}

	HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);
	if (hProcess == NULL) {
		err = GetLastError();
		logger.Error("Failed to open process. Error code: " + std::to_string(err));
		return false;
	}

	LPVOID pMemory = VirtualAllocEx(hProcess, NULL, dllPath.size(), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	if (pMemory == NULL) {
		err = GetLastError();
		CloseHandle(hProcess);
		logger.Error("Failed to allocate memory in target process. Error code: " + std::to_string(err));
		return false;
	}

	WriteProcessMemory(hProcess, pMemory, dllPath.c_str(), dllPath.size(), NULL);
	err = GetLastError();
	if (err != 0) {
		VirtualFreeEx(hProcess, pMemory, 0, MEM_RELEASE);
		CloseHandle(hProcess);
		logger.Error("Failed to write memory in target process. Error code: " + std::to_string(err));
		return false;
	}

	HMODULE hKernel = GetModuleHandleA("kernel32.dll");
	FARPROC pLoadLibrary = GetProcAddress(hKernel, "LoadLibraryA");
	CreateRemoteThread(hProcess, NULL, 0, (LPTHREAD_START_ROUTINE)pLoadLibrary, pMemory, 0, NULL);
	err = GetLastError();
	if (err != 0) {
		VirtualFreeEx(hProcess, pMemory, 0, MEM_RELEASE);
		CloseHandle(hProcess);
		logger.Error("Failed to create remote thread in target process. Error code: " + std::to_string(err));
		return false;
	}

	CloseHandle(hProcess);
	injectedProcesses.insert(processId);
	return true;
}


