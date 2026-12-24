#ifndef CALENDAR_MODELS_NOTE_HPP
#define CALENDAR_MODELS_NOTE_HPP

#include "models/Item.hpp"

class Note : public Item {
public:
    Note() = default;
    Note(const std::string& name, const chrono::Date& date, const std::string& desc = "");
    void printInfo() const override;
};

#endif // CALENDAR_MODELS_NOTE_HPP
