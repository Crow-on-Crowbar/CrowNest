#include "../CrowCommon/AdapterRegistry.h"
#include "../CrowCommon/Logger.h"

int main()
{
    Logger logger;
    AdapterRegistry registry;

    registry.LoadAll();

    try
    {
        std::string dll = registry.FindAdapter("unknown.exe");
        logger.Info("Adapter found: " + dll);
    }
    catch (std::exception& e)
    {
        logger.Error(e.what());
    }

    return 0;
}