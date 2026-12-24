#ifndef CALENDAR_MODELS_TASK_HPP
#define CALENDAR_MODELS_TASK_HPP

#include "models/Item.hpp"
#include <set>
#include <string>

class Task : public Item {
private:
    bool isUrgent_ = false;
    bool isCompleted_ = false;
    std::set<std::string> customTags_;

public:
    Task() = default;
    Task(const std::string& name, const chrono::Date& deadlineDate, const chrono::Time& deadlineTime = chrono::Time(23, 59), const std::string& desc = "");

    void setUrgent(bool urgent);
    bool isUrgent() const;

    void setCompleted(bool completed);
    bool isCompleted() const;

    void addTag(const std::string& tag);
    void removeTag(const std::string& tag);
    bool hasTag(const std::string& tag) const;
    void printTags() const;
    const std::set<std::string>& getCustomTags() const;

    void printInfo() const override;
};

#endif // CALENDAR_MODELS_TASK_HPP
