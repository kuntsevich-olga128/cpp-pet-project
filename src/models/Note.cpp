#include "models/Note.hpp"
#include <iostream>

Note::Note(const std::string& name, const chrono::Date& date, const std::string& desc)
    : Item(name, date, chrono::Time(23, 59), desc) {}

void Note::printInfo() const {
    std::cout << "[NOTE] " << date_.toString() << " | " << name_ << "\n";
}
