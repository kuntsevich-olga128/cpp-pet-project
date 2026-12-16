#include "modes/MainMenuMode.hpp"
//#include "modes/TasksMode.hpp"
//#include "modes/NotesMode.hpp"
//#include "modes/CalendarMode.hpp"
#include "core/DateTime.hpp"
#include <iostream>
#include <string>

MainMenuMode::MainMenuMode(AppContext& ctx) : Mode(ctx) {}

void MainMenuMode::run() {
    context_.logger.log("Opened Main Menu");
    while (true) {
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
   //         TasksMode(context_).run();
        } else if (choice == "2") {
     //       NotesMode(context_).run();
        } else if (choice == "3") {
       //     CalendarMode(context_).run();
        } else if (choice == "4") {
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
