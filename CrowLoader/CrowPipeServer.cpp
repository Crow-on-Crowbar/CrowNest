#include "CrowPipeServer.h"
#include <iostream>
#include <thread>
#include <vector>

CrowPipeServer::CrowPipeServer() : hPipe(INVALID_HANDLE_VALUE), isRunning(false) {}

CrowPipeServer::~CrowPipeServer() { Stop(); }

void CrowPipeServer::Start() {
    isRunning = true;
    std::thread([this]() { ListenLoop(); }).detach();
}

void CrowPipeServer::Stop() {
    isRunning = false;

    if (hPipe != INVALID_HANDLE_VALUE) {
        CloseHandle(hPipe);
        hPipe = INVALID_HANDLE_VALUE;
    }
}

void CrowPipeServer::ListenLoop() {
    hPipe = CreateNamedPipeA(
        pipeName.c_str(),
        PIPE_ACCESS_DUPLEX,
        PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT,
        PIPE_UNLIMITED_INSTANCES,
        1024, 1024, 0, NULL
    );

    if (hPipe == INVALID_HANDLE_VALUE) {
        std::cout << "[ERROR] Failed to create pipe. Error: " << GetLastError() << std::endl;
        return;
    }

    while (isRunning) {
        std::cout << "[SYSTEM] Awaiting new connection..." << std::endl;

        if (ConnectNamedPipe(hPipe, NULL) || GetLastError() == ERROR_PIPE_CONNECTED) {
            std::cout << "[PIPE] Client connected!" << std::endl;
            ProcessPacket();
        }

        DisconnectNamedPipe(hPipe);
    }

    CloseHandle(hPipe);
}

void CrowPipeServer::ProcessPacket() {
    DWORD bytesRead;

    while (isRunning) {
        uint8_t type = 0;
        if (!ReadFile(hPipe, &type, 1, &bytesRead, NULL) || bytesRead == 0) break;

        uint32_t length = 0;
        if (!ReadFile(hPipe, &length, 4, &bytesRead, NULL) || bytesRead == 0) break;

        if (length > 0) {
            std::vector<char> buffer(length + 1, 0);
            if (ReadFile(hPipe, buffer.data(), length, &bytesRead, NULL) && bytesRead > 0) {
                std::string message(buffer.data(), bytesRead);

                std::cout << "[PIPE_MSG] Type: " << (int)type
                    << " | Len: " << length
                    << " | Data: " << message << std::endl;
            }
        }
    }
}