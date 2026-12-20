#ifndef CALENDAR_CORE_STORAGE_HPP
#define CALENDAR_CORE_STORAGE_HPP

#include <string>
#include <vector>
#include <optional>
#include <utility>
#include "models/Task.hpp"
#include "models/Note.hpp"
#include "core/DateTime.hpp"

class Storage {
private:
    std::string tasksPath_;
    std::string notesPath_;
    std::string lastMenuVisitPath_;

public:
    explicit Storage(const std::string& tasksPath = "data/tasks.txt",
                     const std::string& notesPath = "data/notes.txt",
                     const std::string& lastMenuVisitPath = "data/last_menu_visit.txt");

    void saveTasks(const std::vector<Task>& tasks) const;
    std::vector<Task> loadTasks() const;

    void saveNotes(const std::vector<Note>& notes) const;
    std::vector<Note> loadNotes() const;

    void saveLastMenuVisit(const chrono::Date& date, const chrono::Time& time) const;
    std::optional<std::pair<chrono::Date, chrono::Time>> loadLastMenuVisit() const;
};

#endif // CALENDAR_CORE_STORAGE_HPP
