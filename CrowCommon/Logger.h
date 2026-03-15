#pragma once
#include <string>

class Logger {
public:
    void Info(std::string msg);
    void Warn(std::string msg);
    void Error(std::string msg);
private:
    std::string GetCurrentTime();
};