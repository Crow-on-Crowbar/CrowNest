#include "CrowPipeServer.h"
#include <iostream>
#include <thread>
#include <vector>

CrowPipeServer::CrowPipeServer() : m_hPipeIn(INVALID_HANDLE_VALUE), m_hPipeOut(INVALID_HANDLE_VALUE), isRunning(false) {}

CrowPipeServer::~CrowPipeServer() { Stop(); }

void CrowPipeServer::Start() {
    isRunning = true;
    std::thread([this]() { ListenLoop(); }).detach();
}

void CrowPipeServer::Stop() {
    isRunning = false;
    if (m_hPipeIn != INVALID_HANDLE_VALUE) { CloseHandle(m_hPipeIn); m_hPipeIn = INVALID_HANDLE_VALUE; }
    if (m_hPipeOut != INVALID_HANDLE_VALUE) { CloseHandle(m_hPipeOut); m_hPipeOut = INVALID_HANDLE_VALUE; }
}

void CrowPipeServer::Send(uint8_t type, const std::string& data)
{
    if (m_hPipeIn == INVALID_HANDLE_VALUE) return;

    uint32_t length = data.size();
    std::vector<uint8_t> packet;
    packet.push_back(type);
    packet.push_back((length >> 0) & 0xFF);
    packet.push_back((length >> 8) & 0xFF);
    packet.push_back((length >> 16) & 0xFF);
    packet.push_back((length >> 24) & 0xFF);
    packet.insert(packet.end(), data.begin(), data.end());

    DWORD bytesWritten;
    if (!WriteFile(m_hPipeIn, packet.data(), packet.size(), &bytesWritten, NULL))
        std::cout << "[ERROR] WriteFile failed: " << GetLastError() << std::endl;
    else
        std::cout << "[PIPE] Sent - Type: " << (int)type << " | Data: " << data << std::endl;
}

void CrowPipeServer::ListenLoop() {
    m_hPipeIn = CreateNamedPipeA(
        "\\\\.\\pipe\\CrowNest_Pipe_In",
        PIPE_ACCESS_OUTBOUND,
        PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT,
        1, 1024, 1024, 0, NULL
    );

    m_hPipeOut = CreateNamedPipeA(
        "\\\\.\\pipe\\CrowNest_Pipe_Out",
        PIPE_ACCESS_INBOUND,
        PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT,
        1, 1024, 1024, 0, NULL
    );

    if (m_hPipeIn == INVALID_HANDLE_VALUE || m_hPipeOut == INVALID_HANDLE_VALUE) {
        std::cout << "[ERROR] Failed to create pipes." << std::endl;
        return;
    }

    while (isRunning) {
        std::cout << "[SYSTEM] Awaiting new connection..." << std::endl;

        bool inConnected = false, outConnected = false;

        std::thread t1([&]() {
            inConnected = ConnectNamedPipe(m_hPipeIn, NULL) || GetLastError() == ERROR_PIPE_CONNECTED;
            });
        std::thread t2([&]() {
            outConnected = ConnectNamedPipe(m_hPipeOut, NULL) || GetLastError() == ERROR_PIPE_CONNECTED;
            });

        t1.join();
        t2.join();

        if (inConnected && outConnected) {
            std::cout << "[PIPE] Client connected!" << std::endl;
            ProcessPacket();
        }

        DisconnectNamedPipe(m_hPipeIn);
        DisconnectNamedPipe(m_hPipeOut);
    }
}

void CrowPipeServer::ProcessPacket() {
    DWORD bytesRead;

    while (isRunning) {
        uint8_t type = 0;
        if (!ReadFile(m_hPipeOut, &type, 1, &bytesRead, NULL) || bytesRead == 0) break;

        uint32_t length = 0;
        if (!ReadFile(m_hPipeOut, &length, 4, &bytesRead, NULL) || bytesRead == 0) break;

        if (length > 0) {
            std::vector<char> buffer(length + 1, 0);
            if (ReadFile(m_hPipeOut, buffer.data(), length, &bytesRead, NULL) && bytesRead > 0) {
                std::string message(buffer.data(), bytesRead);
                std::cout << "[PIPE_MSG] Type: " << (int)type
                    << " | Len: " << length
                    << " | Data: " << message << std::endl;
            }
        }
    }
}