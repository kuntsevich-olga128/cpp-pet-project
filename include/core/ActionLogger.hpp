#ifndef CALENDAR_CORE_ACTIONLOGGER_HPP
#define CALENDAR_CORE_ACTIONLOGGER_HPP

#include <string>

class ActionLogger {
   private:
    std::string logFilePath_;
   public:
    explicit ActionLogger(const std::string& path = "data/history.log");
    void log(const std::string& action);
    void showHistory() const;
    void clearHistory();
};

#endif