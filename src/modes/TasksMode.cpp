#include "modes/TasksMode.hpp"
#include "core/DateTime.hpp"
#include <iostream>
#include <sstream>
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

    // Убирает пробелы/табы в начале и конце строки и переводит в нижний регистр
    std::string normalizeCmd(const std::string& s) {
        size_t first = s.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";
        size_t last = s.find_last_not_of(" \t\r\n");
        return toLower(s.substr(first, last - first + 1));
    }
}

TasksMode::TasksMode(AppContext& ctx) : Mode(ctx) {}

void TasksMode::run() {
    context_.logger.log("Entered Tasks Manager Mode");
    while (true) {
        std::cout << "\n=== TASKS MANAGER MODE ===\n"
                  << "1. Add task\n"
                  << "2. Redact task\n"
                  << "3. Show tasks (or type: show tasks [DD.MM.YYYY] [DD.MM.YYYY] [tags...])\n"
                  << "0. Back\n> ";

        std::string rawInput;
        std::getline(std::cin, rawInput);
        std::string input = normalizeCmd(rawInput);

        if (input == "0" || input == "back" || input == "exit") {
            context_.logger.log("Exited Tasks Manager Mode");
            break;
        } else if (input == "1" || input == "add task") {
            handleAddTask();
        } else if (input == "2" || input == "redact task") {
            handleRedactTask();
        } else if (input == "3") {
            std::cout << "Enter filter ([DD.MM.YYYY] [DD.MM.YYYY] [tags...]) or press Enter for all:\n> ";
            std::string args;
            std::getline(std::cin, args);
            handleShowTasks(args);
        } else if (input.rfind("show tasks", 0) == 0) {
            std::string args = input.length() > 10 ? input.substr(11) : "";
            handleShowTasks(args);
        } else {
            std::cout << "Unknown command.\n";
        }
    }
}

void TasksMode::handleAddTask() {
    std::string name, dateStr, timeStr, desc, notifLine, tagsLine;

    std::cout << "Enter task name: ";
    std::getline(std::cin, name);
    if (normalizeCmd(name).empty()) {
        std::cout << "Name cannot be empty.\n";
        return;
    }

    std::cout << "Enter deadline date (DD.MM.YYYY, DD.MM or DD): ";
    std::getline(std::cin, dateStr);
    chrono::Date deadlineDate;
    try {
        deadlineDate = chrono::parseDate(normalizeCmd(dateStr));
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
        return;
    }

    std::cout << "Enter deadline time (HH:MM, optional - default 23:59): ";
    std::getline(std::cin, timeStr);
    timeStr = normalizeCmd(timeStr);
    chrono::Time deadlineTime(23, 59);
    if (!timeStr.empty()) {
        try {
            deadlineTime = chrono::parseTime(timeStr);
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
            return;
        }
    }

    std::cout << "Enter description (optional): ";
    std::getline(std::cin, desc);

    Task newTask(name, deadlineDate, deadlineTime, desc);

    std::cout << "Enter notifications (DD.MM.YYYY HH:MM or HH:MM) separated by comma (optional): ";
    std::getline(std::cin, notifLine);
    if (!notifLine.empty()) {
        std::stringstream ss(notifLine);
        std::string item;
        while (std::getline(ss, item, ',')) {
            std::string trimmed = normalizeCmd(item);
            if (!trimmed.empty()) {
                try {
                    auto [nd, nt] = chrono::parseDateAndTime(trimmed);
                    newTask.addNotification(nd, nt);
                } catch (const std::exception& e) {
                    std::cout << "Warning: skipped invalid notification '" << trimmed << "' (" << e.what() << ")\n";
                }
            }
        }
    }


    std::cout << "Enter tags separated by space (e.g. urgent work): ";
    std::getline(std::cin, tagsLine);
    if (!tagsLine.empty()) {
        std::stringstream ss(tagsLine);
        std::string tag;
        while (ss >> tag) {
            newTask.addTag(toLower(tag));
        }
    }

    context_.tasks.push_back(newTask);
    context_.storage.saveTasks(context_.tasks);
    context_.logger.log("Added task: " + name);
    std::cout << "Task successfully added and saved!\n";
}

int TasksMode::findTaskIndexByName(const std::string& query) const {
    std::string lowerQuery = normalizeCmd(query);
    std::vector<int> matches;

    for (size_t i = 0; i < context_.tasks.size(); ++i) {
        std::string lowerName = toLower(context_.tasks[i].getName());
        if (lowerName == lowerQuery) {
            return static_cast<int>(i);
        }
        if (lowerName.find(lowerQuery) != std::string::npos) {
            matches.push_back(static_cast<int>(i));
        }
    }

    if (matches.empty()) {
        std::cout << "No tasks found matching '" << query << "'.\n";
        return -1;
    }
    if (matches.size() == 1) {
        return matches[0];
    }

    std::cout << "\nMultiple tasks matched '" << query << "'. Choose one:\n";
    for (size_t i = 0; i < matches.size(); ++i) {
        std::cout << i + 1 << ". ";
        context_.tasks[matches[i]].printInfo();
    }
    std::cout << "0. Cancel\n> ";

    std::string choiceStr;
    std::getline(std::cin, choiceStr);
    try {
        int subIdx = std::stoi(normalizeCmd(choiceStr)) - 1;
        if (subIdx >= 0 && static_cast<size_t>(subIdx) < matches.size()) {
            return matches[subIdx];
        }
    } catch (...) {}

    return -1;
}

void TasksMode::handleRedactTask() {
    if (context_.tasks.empty()) {
        std::cout << "No tasks available to redact.\n";
        return;
    }

    std::cout << "Enter task name (or press Enter to show all tasks): ";
    std::string rawQuery;
    std::getline(std::cin, rawQuery);
    std::string query = normalizeCmd(rawQuery);

    int idx = -1;
    if (query.empty()) {
        std::cout << "\nAll tasks:\n";
        for (size_t i = 0; i < context_.tasks.size(); ++i) {
            std::cout << i + 1 << ". ";
            context_.tasks[i].printInfo();
        }
        std::cout << "Enter task number (0 to cancel): ";
        std::string numStr;
        std::getline(std::cin, numStr);
        try {
            idx = std::stoi(normalizeCmd(numStr)) - 1;
        } catch (...) {
            return;
        }
        if (idx < 0 || static_cast<size_t>(idx) >= context_.tasks.size()) {
            return;
        }
    } else {
        idx = findTaskIndexByName(query);
        if (idx < 0) return;
    }

    while (true) {
        Task& task = context_.tasks[idx];        
        std::cout << "\n--- REDACTING TASK: " << task.getName() << " (" << task.getDate().toString() << " " << task.getTime().toString() << ") ---\n"
                  << "1. Change name\n"
                  << "2. Change description\n"
                  << "3. Change deadline (date & time)\n"
                  << "4. Manage tags\n"
                  << "5. Redact notifications\n"
                  << "6. Delete task\n"
                  << "0. Back\n> ";


        std::string rawCmd;
        std::getline(std::cin, rawCmd);
        std::string cmd = normalizeCmd(rawCmd);

        if (cmd == "0" || cmd == "back") {
            break;
        } else if (cmd == "1" || cmd == "change name") {
            std::cout << "New name: ";
            std::string newName;
            std::getline(std::cin, newName);
            if (!normalizeCmd(newName).empty()) {
                task.setName(newName);
                context_.storage.saveTasks(context_.tasks);
                context_.logger.log("Changed task name to: " + newName);
            }
        } else if (cmd == "2" || cmd == "change description") {
            std::cout << "New description: ";
            std::string newDesc;
            std::getline(std::cin, newDesc);
            task.setDescription(newDesc);
            context_.storage.saveTasks(context_.tasks);
            context_.logger.log("Updated description for task: " + task.getName());
        } else if (cmd == "3" || cmd == "change deadline") {
            std::cout << "New deadline date (DD.MM.YYYY): ";
            std::string newDateStr;
            std::getline(std::cin, newDateStr);
            newDateStr = normalizeCmd(newDateStr);
            try {
                if (!newDateStr.empty()) {
                    task.setDate(chrono::parseDate(newDateStr));
                }
                std::cout << "New deadline time (HH:MM, or Enter to keep current): ";
                std::string newTimeStr;
                std::getline(std::cin, newTimeStr);
                newTimeStr = normalizeCmd(newTimeStr);
                if (!newTimeStr.empty()) {
                    task.setTime(chrono::parseTime(newTimeStr));
                }
                context_.storage.saveTasks(context_.tasks);
                context_.logger.log("Changed deadline for task: " + task.getName());
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << "\n";
            }
        } else if (cmd == "4" || cmd == "manage tags") {
            handleManageTags(task);
        } else if (cmd == "5" || cmd == "redact notifications") {
            handleRedactNotifications(task);
        } else if (cmd == "6" || cmd == "delete" || cmd == "delete task") {
            std::string deletedName = task.getName();
            context_.tasks.erase(context_.tasks.begin() + idx);
            context_.storage.saveTasks(context_.tasks);
            context_.logger.log("Deleted task: " + deletedName);
            std::cout << "Task deleted.\n";
            break;
        } else {
            std::cout << "Unknown command.\n";
        }
    }
}

void TasksMode::handleManageTags(Task& task) {
    while (true) {
        std::cout << "\n--- MANAGE TAGS (" << task.getName() << ") ---\n"
                  << "1. Show tags\n"
                  << "2. Make urgent\n"
                  << "3. Make not_urgent\n"
                  << "4. Make complete\n"
                  << "5. Make incomplete\n"
                  << "6. Add custom tag\n"
                  << "7. Remove custom tag\n"
                  << "0. Back\n> ";

        std::string rawCmd;
        std::getline(std::cin, rawCmd);
        std::string cmd = normalizeCmd(rawCmd);

        if (cmd == "0" || cmd == "back") {
            break;
        } else if (cmd == "1" || cmd == "show tags") {
            std::cout << "Current tags: ";
            task.printTags();
        } else if (cmd == "2" || cmd == "make urgent") {
            task.addTag("urgent");
            context_.storage.saveTasks(context_.tasks);
            context_.logger.log("Marked task '" + task.getName() + "' as urgent");
            std::cout << "Status updated to urgent.\n";
        } else if (cmd == "3" || cmd == "make not_urgent") {
            task.addTag("not_urgent");context_.storage.saveTasks(context_.tasks);
            context_.logger.log("Marked task '" + task.getName() + "' as not_urgent");
            std::cout << "Status updated to not_urgent.\n";
        } else if (cmd == "4" || cmd == "make complete") {
            task.addTag("complete");
            context_.storage.saveTasks(context_.tasks);
            context_.logger.log("Marked task '" + task.getName() + "' as complete");
            std::cout << "Status updated to complete.\n";
        } else if (cmd == "5" || cmd == "make incomplete") {
            task.addTag("incomplete");
            context_.storage.saveTasks(context_.tasks);
            context_.logger.log("Marked task '" + task.getName() + "' as incomplete");
            std::cout << "Status updated to incomplete.\n";
        } else if (cmd == "6" || cmd.rfind("add ", 0) == 0) {
            std::string tag;
            if (cmd == "6") {
                std::cout << "Enter tag name: ";
                std::getline(std::cin, tag);
            } else {
                tag = cmd.substr(4);
            }
            tag = normalizeCmd(tag);
            if (!tag.empty()) {
                task.addTag(tag);
                context_.storage.saveTasks(context_.tasks);
                context_.logger.log("Added tag '" + tag + "' to task: " + task.getName());
            }
        } else if (cmd == "7" || cmd.rfind("remove ", 0) == 0) {
            std::string tag;
            if (cmd == "7") {
                std::cout << "Enter tag name to remove: ";
                std::getline(std::cin, tag);
            } else {
                tag = cmd.substr(7);
            }
            tag = normalizeCmd(tag);
            if (!tag.empty()) {
                task.removeTag(tag);
                context_.storage.saveTasks(context_.tasks);
                context_.logger.log("Removed tag '" + tag + "' from task: " + task.getName());
            }
        } else {
            std::cout << "Unknown command.\n";
        }
    }
}
            
void TasksMode::handleShowTasks(const std::string& args) {
    std::stringstream ss(normalizeCmd(args));
    std::vector<std::string> tokens;
    std::string token;
    
    while (ss >> token) {
        tokens.push_back(token);
    }
            
    bool hasStart = false, hasEnd = false;
    chrono::Date startDate, endDate;
    std::vector<std::string> filterTags;
    
    for (const auto& t : tokens) {
        if (!hasStart && std::isdigit(static_cast<char>(t[0]))) {
            try {
                startDate = chrono::parseDate(t);
                hasStart = true;
                continue;
            } catch (...) {}
        
        if (hasStart && !hasEnd && std::isdigit(static_cast<char>(t[0]))) {
            try {
                endDate = chrono::parseDate(t);
                hasEnd = true;
                continue;
            } catch (...) {}
        }
        
        filterTags.push_back(t);
    }
            
    if (hasStart && !hasEnd) {
        endDate = startDate;
        hasEnd = true;
    }
            
    std::vector<Task> filtered;
    for (const auto& task : context_.tasks) {
        if (hasStart && hasEnd) {
            if (task.getDate() < startDate || task.getDate() > endDate) {
                continue;
            }
        }
        
        bool matchesAllTags = true;
        for (const auto& reqTag : filterTags) {
            if (!task.hasTag(reqTag)) {
                matchesAllTags = false;
                break;
            }
        }
        
        if (matchesAllTags) {
            filtered.push_back(task);
        }        
    }
            // urgent -> incomplete -> ранняя дата -> раннее время
    if (filterTags.empty()) {
        std::sort(filtered.begin(), filtered.end(), [](const Task& a, const Task& b) {
            if (a.isUrgent() != b.isUrgent()) {
                return a.isUrgent();
            }
            if (a.isCompleted() != b.isCompleted()) {
                return !a.isCompleted();
            }
            if (a.getDate() != b.getDate()) {
                return a.getDate() < b.getDate();
            }
                return a.getTime() < b.getTime();
        });
    }
        
    std::cout << "\n=== TASK LIST (" << filtered.size() << ") ===\n";
    
    if (filtered.empty()) {
        std::cout << "No tasks match your criteria.\n";
    } else {
        for (const auto& task : filtered) {
            task.printInfo();
        }
    }
}
}

void TasksMode::handleRedactNotifications(Task& task) {
    while (true) {
        std::cout << "\n--- REDACT NOTIFICATIONS (" << task.getName() << ") ---\n"
                  << "1. Show notifications\n"
                  << "2. Add notification\n"
                  << "3. Remove notification\n"
                  << "4. Clear all notifications\n"
                  << "0. Back\n> ";

        std::string rawCmd;
        std::getline(std::cin, rawCmd);
        std::string cmd = normalizeCmd(rawCmd);

        if (cmd == "0" || cmd == "back") {
            break;
        } else if (cmd == "1" || cmd == "show notifications") {
            const auto& notifs = task.getNotifications();
            if (notifs.empty()) {
                std::cout << "No notifications set for this task.\n";
            } else {
                std::cout << "Notifications:\n";
                for (size_t i = 0; i < notifs.size(); ++i) {
                    std::cout << "  " << i + 1 << ". "
                              << notifs[i].first.toString() << " "
                              << notifs[i].second.toString() << "\n";
                }
            }
        } else if (cmd == "2" || cmd == "add notification") {
            std::cout << "Enter notification (DD.MM.YYYY HH:MM or HH:MM): ";
            std::string notifStr;
            std::getline(std::cin, notifStr);
            notifStr = normalizeCmd(notifStr);
            if (!notifStr.empty()) {
                try {
                    auto [nd, nt] = chrono::parseDateAndTime(notifStr);
                    task.addNotification(nd, nt);
                    context_.storage.saveTasks(context_.tasks);
                    context_.logger.log("Added notification to task: " + task.getName());
                    std::cout << "Notification added.\n";
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << "\n";
                }
            }
        } else if (cmd == "3" || cmd == "remove notification") {
            const auto& notifs = task.getNotifications();
            if (notifs.empty()) {
                std::cout << "No notifications to remove.\n";
                continue;
            }
            for (size_t i = 0; i < notifs.size(); ++i) {
                std::cout << "  " << i + 1 << ". "
                          << notifs[i].first.toString() << " "
                          << notifs[i].second.toString() << "\n";
            }
            std::cout << "Enter number to remove (0 to cancel): ";
            std::string numStr;
            std::getline(std::cin, numStr);
            try {
                int num = std::stoi(normalizeCmd(numStr));
                if (num > 0 && static_cast<size_t>(num) <= notifs.size()) {
                    task.removeNotification(static_cast<size_t>(num - 1));
                    context_.storage.saveTasks(context_.tasks);
                    context_.logger.log("Removed notification from task: " + task.getName());
                    std::cout << "Notification removed.\n";
                }
            } catch (...) {
                std::cout << "Invalid number.\n";
            }
        } else if (cmd == "4" || cmd == "clear all" || cmd == "clear all notifications") {
            task.clearNotifications();
            context_.storage.saveTasks(context_.tasks);
            context_.logger.log("Cleared all notifications for task: " + task.getName());
            std::cout << "All notifications cleared.\n";
        } else {
            std::cout << "Unknown command.\n";
        }
    }
}
