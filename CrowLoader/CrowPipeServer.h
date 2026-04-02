#pragma once
#include <windows.h>
#include <string>
#include <functional>

class CrowPipeServer {
public:
    CrowPipeServer();
    ~CrowPipeServer();

    void Start();
    void Stop();

private:
    HANDLE hPipe;
    bool isRunning;
    const std::string pipeName = "\\\\.\\pipe\\CrowNest_Pipe";

    void ListenLoop();
    void ProcessPacket();
};