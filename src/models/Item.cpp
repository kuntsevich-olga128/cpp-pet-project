#include "models/Item.hpp"

Item::Item(const std::string& name, const chrono::Date& date, const chrono::Time& time, const std::string& desc)
    : name_(name), date_(date), time_(time), description_(desc) {}

std::string Item::getName() const {
    return name_;
}

void Item::setName(const std::string& name) {
    name_ = name;
}

chrono::Date Item::getDate() const {
    return date_;
}

void Item::setDate(const chrono::Date& date) {
    date_ = date;
}

chrono::Time Item::getTime() const { 
    return time_; 
}

void Item::setTime(const chrono::Time& time) { 
    time_ = time; 
}

std::string Item::getDescription() const {
    return description_;
}

void Item::setDescription(const std::string& desc) {
    description_ = desc;
}

void Item::addNotification(const std::string& notif) {
    notifications_.push_back(notif);
}

const std::vector<std::string>& Item::getNotifications() const {
    return notifications_;
}
