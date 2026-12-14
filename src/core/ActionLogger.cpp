#include "core/ActionLogger.hpp"
#include "core/DateTime.hpp"
#include <fstream>
#include <iostream>

ActionLogger::ActionLogger(const std::string& path) : logFilePath_(path) {}

void ActionLogger::log(const std::string& action) {
    std::ofstream file(logFilePath_, std::ios::app);
    if (file.is_open()) {
        chrono::Date d = chrono::local::date();
        chrono::Time t = chrono::local::time();
        file << "[" << d.toString() << " " << t.toString() << "] " << action << "\n";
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
