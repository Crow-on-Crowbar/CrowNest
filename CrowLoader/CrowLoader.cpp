#include "../CrowCommon/AdapterRegistry.h"
#include "../CrowCommon/Logger.h"
#include "../CrowCommon/ProcessWatcher.h"
#include "../CrowCommon/InjectionEngine.h"

int main()
{
    Logger logger;
    AdapterRegistry registry;
    ProcessWatcher watcher;
    InjectionEngine injector;

    registry.LoadAll();

    const std::string target = "Crow.exe";

    logger.Info("Waiting for process: " + target);

    while (true)
    {
        if (watcher.IsProcessRunning(target))
        {
            DWORD pid = watcher.GetProcessId(target);
            logger.Info("Process found. PID: " + std::to_string(pid));

            try
            {
                std::string dllPath = registry.FindAdapter(target);
                logger.Info("Adapter found: " + dllPath);

                bool success = injector.Inject(pid, dllPath);
                if (success)
                    logger.Info("Injection successful.");
                else
                    logger.Error("Injection failed.");
            }
            catch (std::exception& e)
            {
                logger.Error(e.what());
            }

            break;
        }

        Sleep(1000);
    }

    return 0;
}