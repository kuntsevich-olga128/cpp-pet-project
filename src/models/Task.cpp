#include "models/Task.hpp"
#include <iostream>

Task::Task(const std::string& name, const chrono::Date& deadlineDate, const chrono::Time& deadlineTime, const std::string& desc)
    : Item(name, deadlineDate, deadlineTime, desc) {}

void Task::setUrgent(bool urgent) { isUrgent_ = urgent; }
bool Task::isUrgent() const { return isUrgent_; }

void Task::setCompleted(bool completed) { isCompleted_ = completed; }
bool Task::isCompleted() const { return isCompleted_; }

void Task::addTag(const std::string& tag) {
    if (tag == "urgent") isUrgent_ = true;
    else if (tag == "not_urgent") isUrgent_ = false;
    else if (tag == "complete") isCompleted_ = true;
    else if (tag == "incomplete") isCompleted_ = false;
    else if (!tag.empty()) customTags_.insert(tag);
}

void Task::removeTag(const std::string& tag) {
    customTags_.erase(tag);
}

bool Task::hasTag(const std::string& tag) const {
    if (tag == "urgent") return isUrgent_;
    if (tag == "not_urgent") return !isUrgent_;
    if (tag == "complete") return isCompleted_;
    if (tag == "incomplete") return !isCompleted_;
    return customTags_.count(tag) > 0;
}

void Task::printTags() const {
    std::cout << (isCompleted_ ? "#complete " : "#incomplete ")
              << (isUrgent_ ? "#urgent " : "#not_urgent ");
    for (const auto& tag : customTags_) {
        std::cout << "#" << tag << " ";
    }
    std::cout << "\n";
}

void Task::printInfo() const {
    std::cout << "[TASK] " << (isCompleted_ ? "[X] " : "[ ] ")
              << (isUrgent_ ? "(!) " : "")
              << date_.toString() << " " << time_.toString() << " | " << name_ << "\n";
    if (!description_.empty()) {
        std::cout << "   Desc: " << description_ << "\n";
    }
    std::cout << "   Tags: ";
    printTags();
    
    if (!notifications_.empty()) {
        std::cout << "   Notify: ";
        for (size_t i = 0; i < notifications_.size(); ++i) {
            std::cout << notifications_[i].first.toString() << " " << notifications_[i].second.toString()
                      << (i + 1 < notifications_.size() ? ", " : "");
        }
        std::cout << "\n";
    }

}

const std::set<std::string>& Task::getCustomTags() const {
    return customTags_;
}

