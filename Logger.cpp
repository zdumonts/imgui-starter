#include "Logger.h"

Logger& Logger::GetInstance() {
    static Logger instance;
    return instance;
}

void Logger::SetLevel(const int level) {
    lvl = level;
}

void Logger::SetLogFile(const std::string& filename) {
    logfile.open(filename);
    logfileName = filename;
    if (logfile.is_open())
    {
      logfile.close();
    } else LogError("Unable to open Log file");
}

void Logger::LogInfo(const std::string& message) {
    if (lvl <= 1)
        Log(logtype::Info, message);
}

void Logger::LogWarning(const std::string& message) {
    if (lvl <= 2)
        Log(logtype::Warning, message);
}

void Logger::LogError(const std::string& message) {
    if (lvl <= 3)
        Log(logtype::Error, message);
}

void Logger::LogGameEvent(const std::string& message) {
    if (lvl <= 1)
        Log(logtype::Game, message);
}

void Logger::Log(logtype lt, const std::string& message) {
    std::time_t t = std::time(nullptr);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif

    std::ostringstream ss;
    ss << "[" << std::put_time(&tm, "%H:%M:%S") << "] ";

    switch (lt)
    {
        case logtype::Info:    ss << "[INFO] "; break;
        case logtype::Warning: ss << "[WARN] "; break;
        case logtype::Error:   ss << "[ERROR] "; break;
        case logtype::Game:    ss << "[GAME] "; break;
    }

    ss << message;

    std::string finalMessage = ss.str();

    m_messages.emplace_back(lt, finalMessage);

    logfile.open(logfileName, std::ios::app);
    if (logfile.is_open())
    {
      logfile << finalMessage << "\n";
      logfile.close();
    } else LogError("Unable to open Log file");

}

const std::vector<std::pair<logtype, std::string>>&
Logger::GetMessages() const {
    return m_messages;
}
