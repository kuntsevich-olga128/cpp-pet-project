#include <algorithm>
#include <cmath>
#include <compare>
#include <cstdint>
#include <ctime>
#include <stdexcept>
#include "core/DateTime.hpp"

namespace chrono {
    namespace local {

        Date date() {
            std::time_t now = std::time(nullptr);
            std::tm* localTime = std::localtime(&now);

            int day = localTime->tm_mday;
            int month = localTime->tm_mon + 1;
            int year = localTime->tm_year + 1900;
        
            Date result_date(day, month, year);
            return result_date;
        }

        Time time() {
            std::time_t now = std::time(nullptr);
            std::tm* localTime = std::localtime(&now);

            int hour = localTime->tm_hour;
            int minute = localTime->tm_min;

            Time result_time(hour, minute);
            return result_time;
        }

    }; // namespace local
    
    std::strong_ordering operator <=>(const Date& a, const Date& b) {
        auto cmp_year = a.year_ <=> b.year_;
        auto cmp_month = a.month_ <=> b.month_;
        auto cmp_day = a.day_ <=> b.day_;
        if (cmp_year == 0) {
            if (cmp_month == 0) {
                return cmp_day;
            }
            return cmp_month;
        }
        return cmp_year;
    }
    
    int dateDifference(const Date& a, const Date& b) {
        int years_a = a.year_ - 1900;
        int months_a = a.month_ - 1;
        int days_a = a.day_;
        int repr_a = years_a * 365 + years_a / 4 - years_a / 100 + years_a / 400;
        repr_a += months_a * 30 + (months_a > 1 ? -2 : 0) + (months_a / 2 + 1);
        repr_a += days_a;

        int years_b = b.year_ - 1900;
        int months_b = b.month_ - 1;
        int days_b = b.day_;
        int repr_b = years_b * 365 + years_b / 4 - years_b / 100 + years_b / 400;
        repr_b += months_b * 30 + (months_b > 1 ? -2 : 0) + (months_b / 2 + 1);
        repr_b += days_b;
        
        return repr_b - repr_a;
    }
    
    bool isLeapYear(int year) {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    int daysInMonth(int month, int year) {
        if (month < 1 || month > 12) throw std::invalid_argument("Invalid month: " + std::to_string(month));
        static const int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        if (month == 2 && isLeapYear(year)) return 29;
        return days[month - 1];
    }

    int expandShortYear(int y) {
        if (y >= 0 && y <= 26) return 2000 + y;
        if (y >= 70 && y <= 99) return 1900 + y;
        if (y >= 1900 && y <= 2100) return y;
        throw std::invalid_argument("Invalid or unsupported year: " + std::to_string(y));
    }
    
    // class Date implementation 

        Date::Date() {
            Date local_date = local::date();
            day_ = local_date.getDay();
            month_ = local_date.getMonth();
            year_ = local_date.getYear();
        }

        Date::Date(int day) : Date(day, local::date().getMonth(), local::date().getYear()) {}

        Date::Date(int day, int month) : Date(day, month, local::date().getYear()) {}

        Date::Date(int day, int month, int year) {
            if (month < 1 || month > 12) {
                throw std::out_of_range("Month out of range (1-12): " + std::to_string(month));
            }
            int maxDays = daysInMonth(month, year);
            if (day < 1 || day > maxDays) {
                throw std::out_of_range("Day out of range for given month: " + std::to_string(day));
            }
            day_ = day;
            month_ = month;
            year_ = year;
        }

        
        [[nodiscard]] int Date::getDay() const {
            return day_;
        }
        [[nodiscard]] int Date::getMonth() const {
            return month_;
        }
        [[nodiscard]] int Date::getYear() const {
            return year_;
        }
        [[nodiscard]] WeekDay Date::getWeekDay() const {
            Date local_date=local::date();
            int dif = std::abs(dateDifference(local_date, *this));

            std::time_t now = std::time(nullptr);
            std::tm* local_time = std::localtime(&now);

            int week_day = (local_time->tm_wday + dif) % 7;

            switch (week_day)
            {
                case 0:
                    return WeekDay::Sunday;
                case 1:
                    return WeekDay::Monday;
                case 2:
                    return WeekDay::Tuesday;
                case 3:
                    return WeekDay::Wednesday;
                case 4:
                    return WeekDay::Thursday;
                case 5:
                    return WeekDay::Friday;
                case 6:
                    return WeekDay::Saturday;
                default:
                    throw std::runtime_error("Invalid switch statement in Date::getWeekDay");
            }
        }
        
        bool operator==(const Date& a, const Date& b) {
        return (a <=> b) == 0;
    }
    
    std::string Date::toString() const {
            std::string d = (day_ < 10 ? "0" : "") + std::to_string(day_);
            std::string m = (month_ < 10 ? "0" : "") + std::to_string(month_);
            return d + "." + m + "." + std::to_string(year_);
        }

    Date parseDate(const std::string& str) {
        std::vector<int> parts;
        std::stringstream ss(str);
        std::string token;

        while (std::getline(ss, token, '.')) {
            if (!token.empty()) {
                parts.push_back(std::stoi(token));
            }
        }

        if (parts.size() == 1) {
            return Date(parts[0]);
        } else if (parts.size() == 2) {
            return Date(parts[0], parts[1]);
        } else if (parts.size() == 3) {
            int y = parts[2];
            if (y >= 0 && y <= 26) y += 2000;
            else if (y >= 70 && y <= 99) y += 1900;
            return Date(parts[0], parts[1], y);
        }
        throw std::invalid_argument("Invalid date format: " + str);
    }

    // class Time implementation

        Time::Time() {
            Time local_time = local::time();
            hour_ = local_time.getHour();
            minute_ = local_time.getMinute();
        }
        
        Time::Time(int hour, int minute) {
            if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
                throw std::out_of_range("Time out of range: " + std::to_string(hour) + ":" + std::to_string(minute));
            }
            hour_ = hour;
            minute_ = minute;
        }

        Time::Time(int hour) : Time(hour, 0) {
        }

        [[nodiscard]] int Time::getHour() const {
            return hour_; 
        }
        [[nodiscard]] int Time::getMinute() const {
            return minute_;
        }

        std::string Time::toString() const {
            std::string h = (hour_ < 10 ? "0" : "") + std::to_string(hour_);
            std::string m = (minute_ < 10 ? "0" : "") + std::to_string(minute_);
            return h + ":" + m;
        }

        Time parseTime(const std::string& str) {
            size_t colonPos = str.find(':');
            if (colonPos == std::string::npos) {
                throw std::invalid_argument("Invalid time format (expected HH:MM): " + str);
            }
            int h = std::stoi(str.substr(0, colonPos));
            int m = std::stoi(str.substr(colonPos + 1));
            return Time(h, m);
        }

        std::strong_ordering operator<=>(const Time& a, const Time& b) {
            if (auto cmp = a.hour_ <=> b.hour_; cmp != 0) {
                return cmp;
            }
            return a.minute_ <=> b.minute_;
        }

        bool operator==(const Time& a, const Time& b) {
            return (a <=> b) == 0;
        }

    std::pair<Date, Time> parseDateAndTime(const std::string& str) {
        std::stringstream ss(str);
        std::string part1, part2;
        ss >> part1 >> part2;

        if (part1.empty()) {
            throw std::invalid_argument("Empty date/time string");
        }

        if (part2.empty() && part1.find(':') != std::string::npos) {
            return {local::date(), parseTime(part1)};
        }

        Date d = parseDate(part1);
        Time t = part2.empty() ? Time(9, 0) : parseTime(part2);
        return {d, t};
    }


    Date addDays(const Date& date, int days) {
        std::tm tm_val = {};
        tm_val.tm_mday = date.getDay() + days;
        tm_val.tm_mon = date.getMonth() - 1;
        tm_val.tm_year = date.getYear() - 1900;
        std::mktime(&tm_val);
        return Date(tm_val.tm_mday, tm_val.tm_mon + 1, tm_val.tm_year + 1900);
    }

    std::pair<Date, Date> getWeekRangeByDate(const Date& date) {
        WeekDay wd = date.getWeekDay();
        int offsetToMonday = 0;
        switch (wd) {
            case WeekDay::Monday:    offsetToMonday = 0; break;
            case WeekDay::Tuesday:   offsetToMonday = 1; break;
            case WeekDay::Wednesday: offsetToMonday = 2; break;
            case WeekDay::Thursday:  offsetToMonday = 3; break;
            case WeekDay::Friday:    offsetToMonday = 4; break;
            case WeekDay::Saturday:  offsetToMonday = 5; break;
            case WeekDay::Sunday:    offsetToMonday = 6; break;
        }
        Date monday = addDays(date, -offsetToMonday);
        Date sunday = addDays(monday, 6);
        return {monday, sunday};
    }

    std::pair<Date, Date> getWeekRangeByNumber(int weekNum, int year) {
        if (weekNum < 1 || weekNum > 53) {
            throw std::invalid_argument("Week number must be between 1 and 53");
        }
        Date jan1(1, 1, year);
        auto [firstMonday, _] = getWeekRangeByDate(jan1);
        if (jan1.getWeekDay() == WeekDay::Friday ||
            jan1.getWeekDay() == WeekDay::Saturday ||
            jan1.getWeekDay() == WeekDay::Sunday) {
            firstMonday = addDays(firstMonday, 7);
        }
        Date targetMonday = addDays(firstMonday, (weekNum - 1) * 7);
        Date targetSunday = addDays(targetMonday, 6);
        return {targetMonday, targetSunday};
    }

    std::pair<Date, Date> getMonthRange(const std::string& str) {
        Date today = local::date();
        int month = today.getMonth();
        int year = today.getYear();

        size_t dotPos = str.find('.');
        if (dotPos == std::string::npos) {
            month = std::stoi(str);
        } else {
            month = std::stoi(str.substr(0, dotPos));
            year = expandShortYear(std::stoi(str.substr(dotPos + 1)));
        }
        int lastDay = daysInMonth(month, year);
        return { Date(1, month, year), Date(lastDay, month, year) };
    }

    std::pair<Date, Date> getYearRange(const std::string& str) {
        int rawYear = std::stoi(str);
        int year = expandShortYear(rawYear);
        return { Date(1, 1, year), Date(31, 12, year) };
    }

    bool isStrictlyAfter(const Date& d1, const Time& t1, const Date& d2, const Time& t2) {
        if (d1 != d2) return d1 > d2;
        return t1 > t2;
    }

    bool isAfterOrEqual(const Date& d1, const Time& t1, const Date& d2, const Time& t2) {
        if (d1 != d2) return d1 > d2;
        return t1 >= t2;
    }

}; // namespace chrono
