#include "models/Item.hpp"
#include "core/MyVector.hpp"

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

void Item::addNotification(const chrono::Date& date, const chrono::Time& time) {
    notifications_.push_back({date, time});
}

void Item::clearNotifications() {
    notifications_.clear();
}

void Item::removeNotification(size_t index) {
    if (index < notifications_.size()) {
        notifications_.erase(notifications_.begin() + static_cast<long>(index));
    }
}

const MyVector<std::pair<chrono::Date, chrono::Time>>& Item::getNotifications() const {
    return notifications_;
}
