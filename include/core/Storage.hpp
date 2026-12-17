#ifndef CALENDAR_CORE_STORAGE_HPP
#define CALENDAR_CORE_STORAGE_HPP

#include <string>
#include <vector>
#include "models/Task.hpp"
#include "models/Note.hpp"

class Storage {
private:
    std::string tasksPath_;
    std::string notesPath_;

public:
    explicit Storage(const std::string& tasksPath = "data/tasks.txt",
                     const std::string& notesPath = "data/notes.txt");

    void saveTasks(const std::vector<Task>& tasks) const;
    std::vector<Task> loadTasks() const;

    void saveNotes(const std::vector<Note>& notes) const;
    std::vector<Note> loadNotes() const;
};

#endif // CALENDAR_CORE_STORAGE_HPP
