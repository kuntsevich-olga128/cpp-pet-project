#include "modes/NotesMode.hpp"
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

    std::string normalizeCmd(const std::string& s) {
        size_t first = s.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";
        size_t last = s.find_last_not_of(" \t\r\n");
        return toLower(s.substr(first, last - first + 1));
    }
}

NotesMode::NotesMode(AppContext& ctx) : Mode(ctx) {}

void NotesMode::run() {
    context_.logger.log("Entered Notes Manager Mode");
    while (true) {
        std::cout << "\n=== NOTES MANAGER MODE ===\n"
                  << "1. Add note\n"
                  << "2. Redact note\n"
                  << "3. Show notes (or type: show notes [today | DD.MM.YYYY | DD.MM.YYYY DD.MM.YYYY])\n"
                  << "0. Back\n> ";

        std::string rawInput;
        std::getline(std::cin, rawInput);
        std::string input = normalizeCmd(rawInput);

        if (input == "0" || input == "back" || input == "exit") {
            context_.logger.log("Exited Notes Manager Mode");
            break;
        } else if (input == "1" || input == "add note") {
            handleAddNote();
        } else if (input == "2" || input == "redact note") {
            handleRedactNote();
        } else if (input == "3") {
            std::cout << "Enter filter (today | DD.MM.YYYY | DD.MM.YYYY DD.MM.YYYY) or press Enter for all:\n> ";
            std::string args;
            std::getline(std::cin, args);
            handleShowNotes(args);
        } else if (input.rfind("show notes", 0) == 0) {
            std::string args = input.length() > 10 ? input.substr(11) : "";
            handleShowNotes(args);
        } else {
            std::cout << "Unknown command.\n";
        }
    }
}

void NotesMode::handleAddNote() {
    std::string name, dateStr, desc, notifLine;

    std::cout << "Enter note name: ";
    std::getline(std::cin, name);
    if (normalizeCmd(name).empty()) {
        std::cout << "Name cannot be empty.\n";
        return;
    }

    std::cout << "Enter date (DD.MM.YYYY, DD.MM, DD or Enter for today): ";
    std::getline(std::cin, dateStr);
    dateStr = normalizeCmd(dateStr);

    chrono::Date noteDate;
    if (dateStr.empty() || dateStr == "today") {
        noteDate = chrono::local::date();
    } else {
        try {
            noteDate = chrono::parseDate(dateStr);
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
            return;
        }
    }

    std::cout << "Enter description (optional): ";
    std::getline(std::cin, desc);

    Note newNote(name, noteDate, desc);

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
                    newNote.addNotification(nd, nt);
                } catch (const std::exception& e) {
                    std::cout << "Warning: skipped invalid notification '" << trimmed << "' (" << e.what() << ")\n";
                }
            }
        }
    }

    context_.notes.push_back(newNote);
    context_.storage.saveNotes(context_.notes);
    context_.logger.log("Added note: " + name);
    std::cout << "Note successfully added and saved!\n";
}

int NotesMode::findNoteIndexByName(const std::string& query) const {
    std::string lowerQuery = normalizeCmd(query);
    std::vector<int> matches;

    for (size_t i = 0; i < context_.notes.size(); ++i) {
        std::string lowerName = toLower(context_.notes[i].getName());
        if (lowerName == lowerQuery) {
            return static_cast<int>(i);
        }
        if (lowerName.find(lowerQuery) != std::string::npos) {
            matches.push_back(static_cast<int>(i));
        }
    }

    if (matches.empty()) {
        std::cout << "No notes found matching '" << query << "'.\n";
        return -1;
    }
    if (matches.size() == 1) {
        return matches[0];
    }

    std::cout << "\nMultiple notes matched '" << query << "'. Choose one:\n";
    for (size_t i = 0; i < matches.size(); ++i) {
        std::cout << i + 1 << ". ";
        context_.notes[matches[i]].printInfo();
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

void NotesMode::handleRedactNote() {
    if (context_.notes.empty()) {
        std::cout << "No notes available to redact.\n";
        return;
    }

    std::cout << "Enter note name (or press Enter to show all notes): ";
    std::string rawQuery;
    std::getline(std::cin, rawQuery);
    std::string query = normalizeCmd(rawQuery);

    int idx = -1;
    if (query.empty()) {
        std::cout << "\nAll notes:\n";
        for (size_t i = 0; i < context_.notes.size(); ++i) {
            std::cout << i + 1 << ". ";
            context_.notes[i].printInfo();
        }
        std::cout << "Enter note number (0 to cancel): ";
        std::string numStr;
        std::getline(std::cin, numStr);
        try {
            idx = std::stoi(normalizeCmd(numStr)) - 1;
        } catch (...) {
            return;
        }
        if (idx < 0 || static_cast<size_t>(idx) >= context_.notes.size()) {
            return;
        }
    } else {
        idx = findNoteIndexByName(query);
        if (idx < 0) return;
    }

    while (true) {
        Note& note = context_.notes[idx];
        std::cout << "\n--- REDACTING NOTE: " << note.getName() << " (" << note.getDate().toString() << ") ---\n"
                  << "1. Change name\n"
                  << "2. Change date\n"
                  << "3. Change description\n"
                  << "4. Redact notifications\n"
                  << "5. Delete note\n"
                  << "0. Back\n> ";

        std::string rawCmd;
        std::getline(std::cin, rawCmd);
        std::string cmd = normalizeCmd(rawCmd);

        if (cmd == "0" || cmd == "back") {
            break;
        } else if (cmd == "5" || cmd == "delete" || cmd == "delete note") {
            std::string deletedName = note.getName();
            context_.notes.erase(context_.notes.begin() + idx);
            context_.storage.saveNotes(context_.notes);
            context_.logger.log("Deleted note: " + deletedName);
            std::cout << "Note deleted.\n";
            break;
        } else if (cmd == "1" || cmd == "change name") {
            std::cout << "New name: ";
            std::string newName;
            std::getline(std::cin, newName);
            if (!normalizeCmd(newName).empty()) {
                note.setName(newName);
                context_.storage.saveNotes(context_.notes);
                context_.logger.log("Changed note name to: " + newName);
            }
        } else if (cmd == "2" || cmd == "change date") {
            std::cout << "New date (DD.MM.YYYY): ";
            std::string newDateStr;
            std::getline(std::cin, newDateStr);
            newDateStr = normalizeCmd(newDateStr);
            if (!newDateStr.empty()) {
                try {
                    note.setDate(chrono::parseDate(newDateStr));
                    context_.storage.saveNotes(context_.notes);
                    context_.logger.log("Changed date for note: " + note.getName());
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << "\n";
                }
            }
        } else if (cmd == "3" || cmd == "change description") {
            std::cout << "New description: ";
            std::string newDesc;
            std::getline(std::cin, newDesc);
            note.setDescription(newDesc);
            context_.storage.saveNotes(context_.notes);
            context_.logger.log("Updated description for note: " + note.getName());
        } else if (cmd == "4" || cmd == "redact notifications") {
            handleRedactNotifications(note);
        } else {
            std::cout << "Unknown command.\n";
        }
    }
}

void NotesMode::handleRedactNotifications(Note& note) {
    while (true) {
        std::cout << "\n--- REDACT NOTIFICATIONS (" << note.getName() << ") ---\n"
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
            const auto& notifs = note.getNotifications();
            if (notifs.empty()) {
                std::cout << "No notifications set for this note.\n";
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
                    note.addNotification(nd, nt);
                    context_.storage.saveNotes(context_.notes);
                    context_.logger.log("Added notification to note: " + note.getName());
                    std::cout << "Notification added.\n";
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << "\n";
                }
            }
        } else if (cmd == "3" || cmd == "remove notification") {
            const auto& notifs = note.getNotifications();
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
                    note.removeNotification(static_cast<size_t>(num - 1));
                    context_.storage.saveNotes(context_.notes);
                    context_.logger.log("Removed notification from note: " + note.getName());
                    std::cout << "Notification removed.\n";
                }
            } catch (...) {
                std::cout << "Invalid number.\n";
            }
        } else if (cmd == "4" || cmd == "clear all" || cmd == "clear all notifications") {
            note.clearNotifications();
            context_.storage.saveNotes(context_.notes);
            context_.logger.log("Cleared all notifications for note: " + note.getName());
            std::cout << "All notifications cleared.\n";
        } else {
            std::cout << "Unknown command.\n";
        }
    }
}

void NotesMode::handleShowNotes(const std::string& args) {
    std::stringstream ss(normalizeCmd(args));
    std::vector<std::string> tokens;
    std::string token;
    while (ss >> token) {
        tokens.push_back(token);
    }

    bool hasFilter = false;
    chrono::Date startDate, endDate;

    try {
        if (tokens.size() == 1) {
            if (tokens[0] == "today") {
                startDate = endDate = chrono::local::date();
                hasFilter = true;
            } else {
                startDate = endDate = chrono::parseDate(tokens[0]);
                hasFilter = true;
            }
        } else if (tokens.size() >= 2) {
            startDate = chrono::parseDate(tokens[0]);
            endDate = chrono::parseDate(tokens[1]);
            hasFilter = true;
        }
    } catch (const std::exception& e) {
        std::cout << "Invalid date argument: " << e.what() << "\n";
        return;
    }

    std::vector<Note> filtered;
    for (const auto& note : context_.notes) {
        if (hasFilter) {
            if (note.getDate() < startDate || note.getDate() > endDate) {
                continue;
            }
        }
        filtered.push_back(note);
    }

    std::sort(filtered.begin(), filtered.end(), [](const Note& a, const Note& b) {
        return a.getDate() < b.getDate();
    });

    std::cout << "\n=== NOTES LIST (" << filtered.size() << ") ===\n";
    if (filtered.empty()) {
        std::cout << "No notes match your criteria.\n";
    } else {
        for (const auto& note : filtered) {
            note.printInfo();
        }
    }
}
