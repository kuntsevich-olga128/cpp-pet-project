#include "models/Task.hpp"
#include <iostream>

Task::Task(const std::string& name, const chrono::Date& deadline, const std::string& desc)
    : Item(name, deadline, desc) {}

void Task::setUrgent(bool urgent) {
    isUrgent_ = urgent;
}

bool Task::isUrgent() const {
    return isUrgent_;
}

void Task::setCompleted(bool completed) {
    isCompleted_ = completed;
}

bool Task::isCompleted() const {
    return isCompleted_;
}

void Task::addTag(const std::string& tag) {
    if (tag == "urgent") isUrgent_ = true;
    else if (tag == "not_urgent") isUrgent_ = false;
    else if (tag == "complete") isCompleted_ = true;
    else if (tag == "incomplete") isCompleted_ = false;
    else customTags_.insert(tag);
}

void Task::printInfo() const {
    std::cout << "[TASK] " << (isCompleted_ ? "[X] " : "[ ] ")
              << (isUrgent_ ? "(!) " : "")
              << date_.toString() << " | " << name_ << "\n";
}
