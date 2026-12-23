#include "modes/CalendarMode.hpp"
#include "models/Item.hpp"
#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <cctype>

namespace {
    std::string toLower(const std::string& s) {
        std::string res = s;
        for (char& c : res) {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
        return res;
    }

    std::string normalizeCmd(const std::string& s) {
        size_t first = s.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";
        size_t last = s.find_last_not_of(" \t\r\n");
        return toLower(s.substr(first, last - first + 1));
    }
}

CalendarMode::CalendarMode(AppContext& ctx) : Mode(ctx) {}

void CalendarMode::run() {
    context_.logger.log("Entered Calendar Mode");
    while (true) {
        std::cout << "\n=== CALENDAR MODE === (Display limit: "
                  << (maxItemsLimit_ == 0 ? "Unlimited" : std::to_string(maxItemsLimit_)) << ")\n"
                  << "1. Day [DD.MM.YYYY | DD.MM | DD]\n"
                  << "2. Week [this | next | last | DD.MM.YYYY | WW]\n"
                  << "3. Month [MM.YYYY | MM]\n"
                  << "4. Year [YYYY | YY]\n"
                  << "5. Set display limit\n"
                  << "0. Back\n> ";

        std::string rawInput;
        std::getline(std::cin, rawInput);
        std::string input = normalizeCmd(rawInput);

        if (input == "0" || input == "back" || input == "exit") {
            context_.logger.log("Exited Calendar Mode");
            break;
        } else if (input == "1" || input == "day" || input.rfind("day ", 0) == 0) {
            std::string arg = input.length() > 4 && input.rfind("day ", 0) == 0 ? input.substr(4) : "";
            if (arg.empty()) {
                std::cout << "Enter day (DD.MM.YYYY, DD.MM, DD or Enter for today): ";
                std::getline(std::cin, arg);
            }
            handleDay(normalizeCmd(arg));
        } else if (input == "2" || input == "week" || input.rfind("week ", 0) == 0) {
            std::string arg = input.length() > 5 && input.rfind("week ", 0) == 0 ? input.substr(5) : "";
            if (arg.empty()) {
                std::cout << "Enter week (this, next, last, DD.MM.YYYY or week number WW): ";
                std::getline(std::cin, arg);
            }
            handleWeek(normalizeCmd(arg));
        } else if (input == "3" || input == "month" || input.rfind("month ", 0) == 0) {
            std::string arg = input.length() > 6 && input.rfind("month ", 0) == 0 ? input.substr(6) : "";
            if (arg.empty()) {
                std::cout << "Enter month (MM.YYYY, MM or Enter for current month): ";
                std::getline(std::cin, arg);
            }
            handleMonth(normalizeCmd(arg));
        } else if (input == "4" || input == "year" || input.rfind("year ", 0) == 0) {
            std::string arg = input.length() > 5 && input.rfind("year ", 0) == 0 ? input.substr(5) : "";
            if (arg.empty()) {
                std::cout << "Enter year (YYYY, YY or Enter for current year): ";
                std::getline(std::cin, arg);
            }
            handleYear(normalizeCmd(arg));
        } else if (input == "5" || input == "limit" || input == "set limit") {
            handleSetLimit();
        } else {
            std::cout << "Unknown command.\n";
        }
    }
}

void CalendarMode::handleSetLimit() {
    std::cout << "Enter max number of items to display (0 for unlimited): ";
    std::string valStr;
    std::getline(std::cin, valStr);
    try {
        long val = std::stol(normalizeCmd(valStr));
        if (val < 0) {
            std::cout << "Limit cannot be negative.\n";
            return;
        }
        maxItemsLimit_ = static_cast<size_t>(val);
        std::cout << "Display limit updated.\n";
    } catch (...) {
        std::cout << "Invalid number.\n";
    }
}

void CalendarMode::showItemsInRange(const chrono::Date& start, const chrono::Date& end, const std::string& periodTitle) const {
    std::vector<const Item*> items;

    for (const auto& task : context_.tasks) {
        if (task.getDate() >= start && task.getDate() <= end) {
            items.push_back(&task);
        }
    }
    for (const auto& note : context_.notes) {
        if (note.getDate() >= start && note.getDate() <= end) {
            items.push_back(&note);
        }
    }

    std::sort(items.begin(), items.end(), [](const Item* a, const Item* b) {
        if (a->getDate() != b->getDate()) {
            return a->getDate() < b->getDate();
        }
        return a->getTime() < b->getTime();
    });

    std::cout << "\n=== CALENDAR: " << periodTitle
              << " (" << start.toString() << " - " << end.toString() << ") ===\n";

    if (items.empty()) {
        std::cout << "No tasks or notes for this period.\n";
        return;
    }

    size_t total = items.size();
    size_t toShow = (maxItemsLimit_ > 0 && maxItemsLimit_ < total) ? maxItemsLimit_ : total;

    for (size_t i = 0; i < toShow; ++i) {
        items[i]->printInfo();
    }

    if (toShow < total) {
        std::cout << "... and " << (total - toShow) << " more item(s) hidden by display limit.\n";
    }
}

void CalendarMode::handleDay(const std::string& arg) const {
    try {
        chrono::Date targetDate = (arg.empty() || arg == "today")
                                      ? chrono::local::date()
                                      : chrono::parseDate(arg);
        showItemsInRange(targetDate, targetDate, "DAY");
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}

void CalendarMode::handleWeek(const std::string& arg) const {
    try {
        chrono::Date today = chrono::local::date();
        std::pair<chrono::Date, chrono::Date> range;

        if (arg.empty() || arg == "this") {
            range = chrono::getWeekRangeByDate(today);
        } else if (arg == "next") {
            range = chrono::getWeekRangeByDate(chrono::addDays(today, 7));
        } else if (arg == "last") {
            range = chrono::getWeekRangeByDate(chrono::addDays(today, -7));
        } else if (arg.find('.') != std::string::npos) {
            chrono::Date specificDate = chrono::parseDate(arg);
            range = chrono::getWeekRangeByDate(specificDate);
        } else {
            int weekNum = std::stoi(arg);
            range = chrono::getWeekRangeByNumber(weekNum, today.getYear());
        }

        showItemsInRange(range.first, range.second, "WEEK");
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}

void CalendarMode::handleMonth(const std::string& arg) const {
    try {
        std::string query = arg.empty() ? std::to_string(chrono::local::date().getMonth()) : arg;
        auto [start, end] = chrono::getMonthRange(query);
        showItemsInRange(start, end, "MONTH");
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}

void CalendarMode::handleYear(const std::string& arg) const {
    try {
        std::string query = arg.empty() ? std::to_string(chrono::local::date().getYear()) : arg;
        auto [start, end] = chrono::getYearRange(query);
        showItemsInRange(start, end, "YEAR");
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}
