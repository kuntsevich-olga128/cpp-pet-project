#ifndef CALENDAR_MODES_CALENDARMODE_HPP
#define CALENDAR_MODES_CALENDARMODE_HPP

#include "modes/Mode.hpp"
#include "core/DateTime.hpp"
#include <string>

class CalendarMode : public Mode {
private:
    size_t maxItemsLimit_ = 0;

    void showItemsInRange(const chrono::Date& start, const chrono::Date& end, const std::string& periodTitle) const;
    void handleDay(const std::string& arg) const;
    void handleWeek(const std::string& arg) const;
    void handleMonth(const std::string& arg) const;
    void handleYear(const std::string& arg) const;
    void handleSetLimit();

public:
    explicit CalendarMode(AppContext& ctx);
    void run() override;
};

#endif // CALENDAR_MODES_CALENDARMODE_HPP
