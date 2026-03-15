#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <ctime>
#include <sstream>
#include "Logger.h"

std::string Logger::GetCurrentTime()
{
    std::ostringstream oss;
    std::time_t now = std::time(nullptr);
    tm* t = localtime(&now);
    oss << t->tm_hour << ':'
        << t->tm_min << ':'
        << t->tm_sec;
    return oss.str();
}

void Logger::Info(std::string msg)
{
    std::cout << GetCurrentTime() << " [INFO] " << msg << '\n';
}

void Logger::Warn(std::string msg)
{
    std::cout << GetCurrentTime() << " [WARN] " << msg << '\n';
}

void Logger::Error(std::string msg)
{
    std::cout << GetCurrentTime() << " [ERROR] " << msg << '\n';
}