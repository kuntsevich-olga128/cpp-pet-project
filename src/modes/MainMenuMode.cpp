#include "modes/MainMenuMode.hpp"
#include "modes/TasksMode.hpp"
#include "modes/NotesMode.hpp"
#include "modes/CalendarMode.hpp"
#include "core/DateTime.hpp"
#include <iostream>
#include <string>
#include <vector>

MainMenuMode::MainMenuMode(AppContext& ctx) : Mode(ctx) {}

void MainMenuMode::checkAndShowNotifications(bool showEmptyMessage) {
    chrono::Date nowDate = chrono::local::date();
    chrono::Time nowTime = chrono::local::time();

    auto lastVisitOpt = context_.storage.loadLastMenuVisit();
    chrono::Date lastDate = lastVisitOpt ? lastVisitOpt->first : nowDate;
    chrono::Time lastTime = lastVisitOpt ? lastVisitOpt->second : chrono::Time(0, 0);

    std::vector<std::string> triggered;

    for (const auto& task : context_.tasks) {
        if (task.isCompleted()) continue;
        for (const auto& [nd, nt] : task.getNotifications()) {
            if (chrono::isStrictlyAfter(nd, nt, lastDate, lastTime) &&
                chrono::isAfterOrEqual(nowDate, nowTime, nd, nt)) {
                triggered.push_back("  [TASK @ " + nd.toString() + " " + nt.toString() + "] " +
                                    task.getName() + " (Deadline: " + task.getDate().toString() +
                                    " " + task.getTime().toString() + ")");
            }
        }
    }

    for (const auto& note : context_.notes) {
        for (const auto& [nd, nt] : note.getNotifications()) {
            if (chrono::isStrictlyAfter(nd, nt, lastDate, lastTime) &&
                chrono::isAfterOrEqual(nowDate, nowTime, nd, nt)) {
                triggered.push_back("  [NOTE @ " + nd.toString() + " " + nt.toString() + "] " +
                                    note.getName() + " (" + note.getDate().toString() + ")");
            }
        }
    }

    if (!triggered.empty() || showEmptyMessage) {
        std::cout << "\n=== NOTIFICATIONS SINCE LAST MENU VISIT ("
                  << lastDate.toString() << " " << lastTime.toString() << ") ===\n";
        if (triggered.empty()) {
            std::cout << "  No new notifications.\n";
        } else {
            for (const auto& msg : triggered) {
                std::cout << msg << "\n";
            }
        }
    }

    context_.storage.saveLastMenuVisit(nowDate, nowTime);
}

void MainMenuMode::run() {
    context_.logger.log("Opened Main Menu");
    bool isFirstOpen = true;

    while (true) {
        checkAndShowNotifications(isFirstOpen);
        isFirstOpen = false;

        chrono::Date today = chrono::local::date();
        std::cout << "\n========================================\n";
        std::cout << "Today is: " << today.toString() << "\n";
        std::cout << "--- URGENT TASKS (NEXT 24H) ---\n";

        bool hasUrgent = false;
        for (const auto& task : context_.tasks) {
            int diff = chrono::dateDifference(today, task.getDate());
            if (!task.isCompleted() && task.isUrgent() && (diff == 0 || diff == 1)) {
                task.printInfo();
                hasUrgent = true;
            }
        }
        if (!hasUrgent) {
            std::cout << "No urgent tasks for the next 24 hours.\n";
        }

        std::cout << "\nSelect mode:\n"
                  << "1. Tasks manager mode\n"
                  << "2. Notes manager mode\n"
                  << "3. Calendar mode\n"
                  << "4. Action history\n"
                  << "0. Exit\n> ";

        std::string choice;
        std::getline(std::cin, choice);

        if (choice == "0" || choice == "exit") {
            context_.logger.log("Exited application");
            break;
        } else if (choice == "1") {
            TasksMode(context_).run();
            context_.logger.log("Returned to Main Menu");
        } else if (choice == "2") {
      //      NotesMode(context_).run();
            context_.logger.log("Returned to Main Menu");
        } else if (choice == "3") {
        //    CalendarMode(context_).run();
            context_.logger.log("Returned to Main Menu");
        } else if (choice == "4") {
            context_.logger.log("Viewed Action History");
            context_.logger.showHistory();
            std::cout << "Type 'clear' to clear history or press Enter to return: ";
            std::string cmd;
            std::getline(std::cin, cmd);
            if (cmd == "clear") {
                context_.logger.clearHistory();
            }
        } else {
            std::cout << "Unknown command. Try again.\n";
        }
    }
}
