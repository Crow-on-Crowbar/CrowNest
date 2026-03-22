#include "InjectionEngine.h"
#include "Logger.h"

/// <summary>
/// Injects a DLL into the target process using CreateRemoteThread and LoadLibraryA.
/// </summary>
/// <param name="processId"></param>
/// <param name="dllPath"></param>
/// <returns></returns>
bool InjectionEngine::Inject(DWORD processId, std::string dllPath)
{
	Logger logger;
	DWORD err = 0;

	if (injectedProcesses.find(processId) != injectedProcesses.end()) {
		logger.Warn("Process " + std::to_string(processId) + " has already been injected.");
		return false;
	}

	// Open target process with necessary permissions
	HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);
	if (hProcess == NULL) {
		err = GetLastError();
		logger.Error("Failed to open process. Error code: " + std::to_string(err));
		return false;
	}

	// Allocate memory in target process for DLL path
	LPVOID pMemory = VirtualAllocEx(hProcess, NULL, dllPath.size() + 1, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	if (pMemory == NULL) {
		err = GetLastError();
		CloseHandle(hProcess);
		logger.Error("Failed to allocate memory in target process. Error code: " + std::to_string(err));
		return false;
	}

	// Write DLL path to allocated memory
	BOOL result = WriteProcessMemory(hProcess, pMemory, dllPath.c_str(), dllPath.size() + 1, NULL);
	err = GetLastError();

	// Check if WriteProcessMemory succeeded
	if (!result) {
		err = GetLastError();
		VirtualFreeEx(hProcess, pMemory, 0, MEM_RELEASE);
		CloseHandle(hProcess);
		logger.Error("Failed to write memory in target process. Error code: " + std::to_string(err));
		return false;
	}

	// Get address of LoadLibraryA in kernel32.dll
	HMODULE hKernel = GetModuleHandleA("kernel32.dll");
	FARPROC pLoadLibrary = GetProcAddress(hKernel, "LoadLibraryA");

	// Create remote thread to execute LoadLibraryA with our DLL path
	HANDLE hThread = CreateRemoteThread(hProcess, NULL, 0, (LPTHREAD_START_ROUTINE)pLoadLibrary, pMemory, 0, NULL);
	if (hThread == NULL) {
		err = GetLastError();
		VirtualFreeEx(hProcess, pMemory, 0, MEM_RELEASE);
		CloseHandle(hProcess);
		logger.Error("Failed to create remote thread in target process. Error code: " + std::to_string(err));
		return false;
	}

	CloseHandle(hProcess);
	injectedProcesses.insert(processId);
	return true;
}


