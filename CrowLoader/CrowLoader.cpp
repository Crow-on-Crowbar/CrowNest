#include <iostream>
#include <thread>
#include <windows.h>
#include "CrowPipeServer.h"

int main()
{
    SetConsoleTitleA("CrowNest IPC Debug Server");

    std::cout << "========================================" << std::endl;
    std::cout << "   CrowNest IPC Milestone 2 Tester" << std::endl;
    std::cout << "========================================" << std::endl;

    CrowPipeServer pipeServer;

    std::cout << "[SYSTEM] Initializing Pipe Server..." << std::endl;
    pipeServer.Start();

    std::cout << "[SYSTEM] Server is now LISTENING." << std::endl;
    std::cout << "[INFO] Please run Moonlighter with the CrowAdapter." << std::endl;
    std::cout << "----------------------------------------" << std::endl;


    while (true)
    {
        Sleep(1000);
    }

    return 0;
}