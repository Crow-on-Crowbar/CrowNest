#include "../CrowCommon/Logger.h"

int main()
{
    Logger logger;
    logger.Info("Hello CrowNest!");
    logger.Warn("Warn test");
    logger.Error("Error test");
    return 0;
}