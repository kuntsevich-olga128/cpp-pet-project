#ifndef CALENDAR_MODELS_ITEM_HPP
#define CALENDAR_MODELS_ITEM_HPP

#include "core/DateTime.hpp"
#include "core/MyVector.hpp"
#include <string>
#include <utility>

class Item {
protected:
    std::string name_;
    chrono::Date date_;
    chrono::Time time_;
    std::string description_;
    MyVector<std::pair<chrono::Date, chrono::Time>> notifications_;

public:
    Item() =  default;
    Item(const std::string& name, const chrono::Date& date, const chrono::Time& time = chrono::Time(23, 59), const std::string& desc = "");
    virtual ~Item() = default;
    
    std::string getName() const;
    void setName(const std::string& name);

    chrono::Date getDate() const;
    void setDate(const chrono::Date& date);
    
    chrono::Time getTime() const;
    void setTime(const chrono::Time& time);
    
    std::string getDescription() const;
    void setDescription(const std::string& desc);
    
    void addNotification(const chrono::Date& date, const chrono::Time& time);
    void clearNotifications();
    void removeNotification(size_t index);
    const MyVector<std::pair<chrono::Date, chrono::Time>>& getNotifications() const;

    virtual void printInfo() const = 0;
};

#endif // CALENDAR_MODELS_ITEM_HPP
