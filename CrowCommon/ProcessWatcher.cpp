
#include "ProcessWatcher.h"
#include <Windows.h>
#include <TlHelp32.h>

std::vector<std::string> ProcessWatcher::GetProcessList()
{
    std::vector<std::string> processList;

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32 entry;
    entry.dwSize = sizeof(PROCESSENTRY32);

    if (Process32First(snapshot, &entry))
    {
        do {
            std::wstring ws(entry.szExeFile);
            std::string name(ws.begin(), ws.end());
            processList.push_back(name);
        } while (Process32Next(snapshot, &entry));
    }

    CloseHandle(snapshot);
    return processList;
}

bool ProcessWatcher::IsProcessRunning(std::string processName)
{
    std::vector<std::string> list = GetProcessList();
    for (auto& name : list)
    {
        if (name == processName)
        {
            return true;
        }
    }
    return false;
}

DWORD ProcessWatcher::GetProcessId(const std::string& processName)
{
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32 entry;
    entry.dwSize = sizeof(PROCESSENTRY32);

    if (Process32First(snapshot, &entry))
    {
        do {
            std::wstring ws(entry.szExeFile);
            std::string name(ws.begin(), ws.end());

            if (name == processName)
            {
                CloseHandle(snapshot);
                return entry.th32ProcessID;
			}
        } while (Process32Next(snapshot, &entry));
    }
    CloseHandle(snapshot);
    return 0;
}
