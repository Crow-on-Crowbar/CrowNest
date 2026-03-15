#include <Windows.h>
#include "../CrowCommon/ProcessWatcher.h"
#include "../CrowCommon/Logger.h"

int main()
{
	ProcessWatcher watcher;
	Logger logger;

	bool result = watcher.IsProcessRunning("eldenring.exe");

	if (result == true)
	{
		logger.Info("Game Detected");
	}
	else
	{
		logger.Warn("Game Not Detected");
	}

    return 0;
}