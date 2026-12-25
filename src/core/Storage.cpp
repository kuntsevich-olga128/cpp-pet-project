#include "core/DateTime.hpp"
#include "core/MyVector.hpp"
#include "core/Storage.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

namespace {
    std::string escapeStr(const std::string& s) {
        std::string res = s;
        for (char& c : res) {
            if (c == '|' || c == '\n' || c == '\r') c = ' ';
        }
        return res;
    }

    MyVector<std::string> splitStr(const std::string& s, char delim) {
        MyVector<std::string> parts;
        std::stringstream ss(s);
        std::string item;
        while (std::getline(ss, item, delim)) {
            parts.push_back(item);
        }
        return parts;
    }
}

void Storage::saveTasks(const MyVector<Task>& tasks) const {
    std::ofstream file(tasksPath_, std::ios::trunc);
    if (!file.is_open()) return;

    for (const auto& t : tasks) {
        file << escapeStr(t.getName()) << "|"
             << t.getDate().toString() << "|"
             << t.getTime().toString() << "|"
             << (t.isUrgent() ? "1" : "0") << "|"
             << (t.isCompleted() ? "1" : "0") << "|"
             << escapeStr(t.getDescription()) << "|";

        const auto& notifs = t.getNotifications();
        for (size_t i = 0; i < notifs.size(); ++i) {
            file << notifs[i].first.toString() << " " << notifs[i].second.toString()
                 << (i + 1 < notifs.size() ? "," : "");
        }
        file << "|";

        const auto& tags = t.getCustomTags();
        size_t count = 0;
        for (const auto& tag : tags) {
            file << escapeStr(tag) << (++count < tags.size() ? "," : "");
        }
        file << "\n";
    }
}

MyVector<Task> Storage::loadTasks() const {
    MyVector<Task> tasks;
    std::ifstream file(tasksPath_);
    if (!file.is_open()) return tasks;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        MyVector<std::string> fields = splitStr(line, '|');
        if (fields.size() < 6) continue;

        try {
            std::string name = fields[0];
            chrono::Date date = chrono::parseDate(fields[1]);
            chrono::Time time = chrono::parseTime(fields[2]);
            bool urgent = (fields[3] == "1");
            bool completed = (fields[4] == "1");
            std::string desc = fields[5];

            Task t(name, date, time, desc);
            t.setUrgent(urgent);
            t.setCompleted(completed);

            if (fields.size() > 6 && !fields[6].empty()) {
                for (const auto& n : splitStr(fields[6], ',')) {
                    if (!n.empty()) {
                        auto [nd, nt] = chrono::parseDateAndTime(n);
                        t.addNotification(nd, nt);
                    }
                }
            }
            if (fields.size() > 7 && !fields[7].empty()) {
                for (const auto& tag : splitStr(fields[7], ',')) {
                    if (!tag.empty()) t.addTag(tag);
                }
            }
            tasks.push_back(t);
        } catch (const std::exception& e) {
            std::cerr << "[Warning] Skipped corrupted record in storage: " << e.what() << "\n";
        }

    }
    return tasks;
}

void Storage::saveNotes(const MyVector<Note>& notes) const {
    std::ofstream file(notesPath_, std::ios::trunc);
    if (!file.is_open()) return;

    for (const auto& n : notes) {
        file << escapeStr(n.getName()) << "|"
             << n.getDate().toString() << "|"
             << escapeStr(n.getDescription()) << "|";

        const auto& notifs = n.getNotifications();
        for (size_t i = 0; i < notifs.size(); ++i) {
            file << notifs[i].first.toString() << " " << notifs[i].second.toString()
                 << (i + 1 < notifs.size() ? "," : "");
        }
        file << "\n";
    }
}

MyVector<Note> Storage::loadNotes() const {
    MyVector<Note> notes;
    std::ifstream file(notesPath_);
    if (!file.is_open()) return notes;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        MyVector<std::string> fields = splitStr(line, '|');
        if (fields.size() < 3) continue;

        try {
            Note n(fields[0], chrono::parseDate(fields[1]), fields[2]);
            if (fields.size() > 3 && !fields[3].empty()) {
                for (const auto& notifStr : splitStr(fields[3], ',')) {
                    if (!notifStr.empty()) {
                        auto [nd, nt] = chrono::parseDateAndTime(notifStr);
                        n.addNotification(nd, nt);
                    }
                }
            }
            notes.push_back(n);
        } catch (const std::exception& e) {
            std::cerr << "[Warning] Skipped corrupted record in storage: " << e.what() << "\n";
        }
    }
    return notes;
}


Storage::Storage(const std::string& tasksPath, const std::string& notesPath, const std::string& lastMenuVisitPath)
    : tasksPath_(tasksPath), notesPath_(notesPath), lastMenuVisitPath_(lastMenuVisitPath) {}

void Storage::saveLastMenuVisit(const chrono::Date& date, const chrono::Time& time) const {
    std::ofstream file(lastMenuVisitPath_, std::ios::trunc);
    if (file.is_open()) {
        file << date.toString() << " " << time.toString() << "\n";
    }
}

std::optional<std::pair<chrono::Date, chrono::Time>> Storage::loadLastMenuVisit() const {
    std::ifstream file(lastMenuVisitPath_);
    if (!file.is_open()) return std::nullopt;

    std::string line;
    if (std::getline(file, line) && !line.empty()) {
        try {
            return chrono::parseDateAndTime(line);
        } catch (const std::exception& e) {
            std::cerr << "[Warning] Corrupted last visit timestamp: " << e.what() << "\n";
        }

    }
    return std::nullopt;
}

