#include "core/ActionLogger.hpp"
#include "core/DateTime.hpp"
#include <fstream>
#include <iostream>

ActionLogger::ActionLogger(const std::string& path) : logFilePath_(path) {}

void ActionLogger::setLogLevel(LogLevel level) {
    minLevel_ = level;
}

std::string ActionLogger::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG:   return "DEBUG";
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR:   return "ERROR";
    }
    return "INFO";
}

void ActionLogger::log(const std::string& action, LogLevel level) {
    if (level < minLevel_) return;

    chrono::Date d = chrono::local::date();
    chrono::Time t = chrono::local::time();
    std::string entry = "[" + d.toString() + " " + t.toString() + "] [" + levelToString(level) + "] " + action;

    if (minLevel_ == LogLevel::DEBUG) {
        std::cout << "\033[90m" << entry << "\033[0m\n";
    }

    std::ofstream file(logFilePath_, std::ios::app);
    if (file.is_open()) {
        file << entry << "\n";
    }
}

void ActionLogger::showHistory() const {
    std::ifstream file(logFilePath_);
    std::cout << "\n=== ACTION HISTORY ===\n";
    if (!file.is_open() || file.peek() == std::ifstream::traits_type::eof()) {
        std::cout << "History is empty.\n";
        return;
    }
    std::string line;
    while (std::getline(file, line)) {
        std::cout << line << "\n";
    }
}

void ActionLogger::clearHistory() {
    std::ofstream file(logFilePath_, std::ios::trunc);
    std::cout << "History cleared.\n";
}
