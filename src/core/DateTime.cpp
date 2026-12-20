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


    // class Date implementation 

    // NEED TO KEEP INVARIANT!!!
        Date::Date() {
            Date local_date = local::date();
            day_ = local_date.getDay();
            month_ = local_date.getMonth();
            year_ = local_date.getYear();
        }
        Date::Date(int day) {
            Date local_date = local::date();
            day_ = day;
            month_ = local_date.getMonth();
            year_ = local_date.getYear();
        }
        Date::Date(int day, int month) {
            Date local_date = local::date();
            day_ = day;
            month_ = month;
            year_ = local_date.getYear();
        }
        Date::Date(int day, int month, int year) {
            day_ = day;
            month_ = month;
            year_ = year;
        }

        // need to add default move and copy constructors
        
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

    // NEED TO KEEP INVARIANT!!!
        Time::Time() {
            Time local_time = local::time();
            hour_ = local_time.getHour();
            minute_ = local_time.getMinute();
        }
        Time::Time(int hour) {
            hour_ = hour;
            minute_ = 0;
        }
        Time::Time(int hour, int minute) {
            hour_ = hour;
            minute_ = minute;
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
            if (h < 0 || h > 23 || m < 0 || m > 59) {
                throw std::out_of_range("Time out of range: " + str);
            }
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

        // Если введено только время (например "14:30") — ставим сегодняшнюю дату
        if (part2.empty() && part1.find(':') != std::string::npos) {
            return {local::date(), parseTime(part1)};
        }

        Date d = parseDate(part1);
        Time t = part2.empty() ? Time(9, 0) : parseTime(part2);
        return {d, t};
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
