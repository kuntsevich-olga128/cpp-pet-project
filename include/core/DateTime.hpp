#ifndef CALENDAR_CORE_DATETIME_HPP
#define CALENDAR_CORE_DATETIME_HPP

#include <compare>
#include <cstdint>
#include <ctime>
#include <sstream>
#include <vector>

namespace chrono {
    class Date;
    class Time;

    namespace local {
        [[nodiscard]] Date date();
        [[nodiscard]] Time time();
    }
    
    enum class WeekDay : std::uint8_t {Monday, Tuesday, Wednesday, Thursday, Friday, Saturday, Sunday};

    class Date {
       public:
        Date();
        Date(int day);
        Date(int day, int month);
        Date(int day, int month, int year);

        [[nodiscard]] int getDay() const;
        [[nodiscard]] int getMonth() const;
        [[nodiscard]] int getYear() const;
        [[nodiscard]] std::string toString() const;
        WeekDay getWeekDay() const;

        friend int dateDifference(const Date& a, const Date& b);
        friend std::strong_ordering operator <=>(const Date& a, const Date& b);
        friend bool operator==(const Date& a, const Date& b);
       private:
        int day_;
        int month_;
        int year_;
        bool checkInvariant(int day, int month, int year);

    };

    Date parseDate(const std::string& str);

    int dateDifference(const Date& a, const Date& b);

    class Time {
       public:
        Time();
        Time(int hour);
        Time(int hour, int minute);

        int getHour() const;
        int getMinute() const;

        [[nodiscard]] std::string toString() const;
        friend std::strong_ordering operator<=>(const Time& a, const Time& b);
        friend bool operator==(const Time& a, const Time& b);

       private:
        int hour_;
        int minute_;
    };

    bool isLeapYear(int year);
    int daysInMonth(int month, int year);
    Date addDays(const Date& date, int days);
    int expandShortYear(int y);

    std::pair<Date, Date> getWeekRangeByDate(const Date& date);
    std::pair<Date, Date> getWeekRangeByNumber(int weekNum, int year);
    std::pair<Date, Date> getMonthRange(const std::string& str);
    std::pair<Date, Date> getYearRange(const std::string& str);


    Time parseTime(const std::string& str);

    std::pair<Date, Time> parseDateAndTime(const std::string& str);
    bool isAfterOrEqual(const Date& d1, const Time& t1, const Date& d2, const Time& t2);
    bool isStrictlyAfter(const Date& d1, const Time& t1, const Date& d2, const Time& t2);
};

#endif