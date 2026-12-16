#ifndef CALENDAR_CORE_DATETIME_HPP
#define CALENDAR_CORE_DATETIME_HPP

#include <compare>
#include <cstdint>
#include <ctime>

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

    int dateDifference(const Date& a, const Date& b);

    class Time {
       public:
        Time();
        Time(int hour);
        Time(int hour, int minute);

        int getHour() const;
        int getMinute() const;

        [[nodiscard]] std::string toString() const;
       
       private:
        int hour_;
        int minute_;
    };
};

#endif