#define WIN32_LEAN_AND_MEAN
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

    void Send(uint8_t type, const std::string& data);

private:
	HANDLE m_hPipeIn;
	HANDLE m_hPipeOut;

    bool isRunning;
    const std::string pipeName = "\\\\.\\pipe\\CrowNest_Pipe";

    void ListenLoop();
    void ProcessPacket();
};