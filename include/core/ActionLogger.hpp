#ifndef CALENDAR_CORE_ACTIONLOGGER_HPP
#define CALENDAR_CORE_ACTIONLOGGER_HPP

#include <string>

enum class LogLevel {
    DEBUG = 0,
    INFO = 1,
    WARNING = 2,
    ERROR = 3
};

class ActionLogger {
private:
    std::string logFilePath_;
    LogLevel minLevel_ = LogLevel::INFO;

    static std::string levelToString(LogLevel level);

public:
    explicit ActionLogger(const std::string& path = "data/history.log");

    void setLogLevel(LogLevel level);
    void log(const std::string& action, LogLevel level = LogLevel::INFO);
    void showHistory() const;
    void clearHistory();
};

#endif // CALENDAR_CORE_ACTIONLOGGER_HPP
