#pragma once
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <ctime>

enum class logtype {
    Info,
    Warning,
    Error,
    Game
};

class Logger {
public:
    static Logger& GetInstance();

    void SetLevel(const int level);
    void SetLogFile(const std::string& filename);
    void LogInfo(const std::string& message);
    void LogWarning(const std::string& message);
    void LogError(const std::string& message);
    void LogGameEvent(const std::string& message);

    const std::vector<std::pair<logtype, std::string>>& GetMessages() const;

private:
    void Log(logtype level, const std::string& message);

    int lvl = 1; // Default level of 1: shows all logs
    std::ofstream logfile;
    std::string logfileName;
    std::vector<std::pair<logtype, std::string>> m_messages;
};
