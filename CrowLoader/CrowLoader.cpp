#include <iostream>
#include <thread>
#include <windows.h>
#include "CrowPipeServer.h"

int main()
{
    SetConsoleTitleA("CrowNest IPC Debug Server");

    CrowPipeServer pipeServer;

    std::cout << "[SYSTEM] Initializing Pipe Server..." << std::endl;
    pipeServer.Start();

    std::cout << "[SYSTEM] Server is now LISTENING." << std::endl;
    std::cout << "[INFO] Please run Moonlighter with the CrowAdapter." << std::endl;
    std::cout << "----------------------------------------" << std::endl;


    std::string input;
    while (std::getline(std::cin, input))
    {
        std::cout << "[CMD] Input: " << input << std::endl;

        if (input.substr(0, 9) == "SET_GOLD ")
        {
            std::string amount = input.substr(9);
            std::cout << "[CMD] SET_GOLD: " << amount << std::endl;
            pipeServer.Send(0x10, amount);
        }
        else
        {
            std::cout << "[CMD] Unknown command: " << input << std::endl;
        }
    }

    return 0;
}