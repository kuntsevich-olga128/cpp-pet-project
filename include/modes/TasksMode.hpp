#ifndef CALENDAR_MODES_TASKSMODE_HPP
#define CALENDAR_MODES_TASKSMODE_HPP

#include "modes/Mode.hpp"
#include <string>
#include <vector>

class TasksMode : public Mode {
private:
    void handleAddTask();
    void handleRedactTask();
    void handleManageTags(Task& task);
    void handleShowTasks(const std::string& args);
    void handleRedactNotifications(Task& task);
    int findTaskIndexByName(const std::string& query) const;

public:
    explicit TasksMode(AppContext& ctx);
    void run() override;
};

#endif // CALENDAR_MODES_TASKSMODE_HPP
