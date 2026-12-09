#ifndef DATETIMECPP
#define DATETIMECPP

#include <cstdint>
#include <ctime>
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
    
    // class Date implementation 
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

        int Date::getDay() {
            return day_;
        }
        int Date::getMonth() {
            return month_;
        }
        int Date::getYear() {
            return year_;
        }
        WeekDay Date::getWeekDay() {return WeekDay::Monday;}; // MISSING IMPLEMENTATION

    // class Time implementation
    /*
        // NOT IMPLEMENTED YET!!!

        Time();
        Time(int hour);
        Time(int hour, int minute);

        int getHour();
        int getTime();
    */
}; // namespace chrono

#endif