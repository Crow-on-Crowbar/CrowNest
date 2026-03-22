#include "../CrowCommon/AdapterRegistry.h"
#include "../CrowCommon/Logger.h"
#include "../CrowCommon/ProcessWatcher.h"
#include "../CrowCommon/InjectionEngine.h"
#include "../CrowCommon/AdapterManifest.h"
#include "../CrowCommon/SafeMode.h"

#include <thread>

int main()
{
    Logger logger;
    AdapterRegistry registry;
    ProcessWatcher watcher;
    InjectionEngine injector;
	AdapterManifest manifest;
	SafeMode safeMode(3);

    registry.LoadAll();

    const std::string target = "Crow.exe";

    logger.Info("Waiting for process: " + target);

    while (safeMode.IsSafe())
    {
        if (watcher.IsProcessRunning(target))
        {
            DWORD pid = watcher.GetProcessId(target);
            logger.Info("Process found. PID: " + std::to_string(pid));

            try
            {
                manifest = registry.FindManifest(target);
                std::string dllPath = "Adapters/" + manifest.dllName;
                Sleep(manifest.injectDelayMs);

                bool success = injector.Inject(pid, dllPath);
                if (success) {
                    logger.Info("Injection successful.");

					// Monitor the process in a separate thread
                    HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
                    std::thread monitor([hProcess, &logger]() {
                        WaitForSingleObject(hProcess, INFINITE);
                        logger.Info("Process terminated.");
                        CloseHandle(hProcess);
                        });
                    monitor.detach();
                } else {
					safeMode.RecordFailure();
                    logger.Error("Injection failed.");
                }
            }
            catch (std::exception& e)
            {
                logger.Error(e.what());
            }

            break;
        }

        Sleep(1000);
    }
    if (!safeMode.IsSafe())
    {
        logger.Warn("Exceeded maximum injection attempts. Entering safe mode.");
	}
    Sleep(INFINITE);
    return 0;
}