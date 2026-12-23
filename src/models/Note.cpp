#include "models/Note.hpp"
#include <iostream>

Note::Note(const std::string& name, const chrono::Date& date, const std::string& desc)
    : Item(name, date, chrono::Time(23, 59), desc) {}

void Note::printInfo() const {
    std::cout << "[NOTE] " << date_.toString() << " | " << name_ << "\n";
    if (!description_.empty()) {
        std::cout << "   Desc: " << description_ << "\n";
    }
    if (!notifications_.empty()) {
        std::cout << "   Notify: ";
        for (size_t i = 0; i < notifications_.size(); ++i) {
            std::cout << notifications_[i].first.toString() << " "
                      << notifications_[i].second.toString()
                      << (i + 1 < notifications_.size() ? ", " : "");
        }
        std::cout << "\n";
    }
}
