#include <Windows.h>
#include "../CrowSDK/IAdapter.h"
#include "../CrowCommon/Logger.h"

int main()
{
    Logger logger;

    HMODULE dll = LoadLibrary(L"CrowAdapter.dll");
    if (dll == nullptr)
    {
        logger.Error("DLL load failed!");
        return 1;
    }
    logger.Info("DLL loaded!");

    auto createAdapter = (IAdapter * (*)())GetProcAddress(dll, "CreateAdapter");
    if (createAdapter == nullptr)
    {
        logger.Error("CreateAdapter not found!");
        return 1;
    }
    logger.Info("CreateAdapter found!");

    IAdapter* adapter = createAdapter();
    adapter->Attach();

    return 0;
}