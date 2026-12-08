#ifndef DATETIMEHPP
#define DATETIMEHPP

#include <cstdint>
#include <ctime>

namespace chrono {
    class Date;
    class Time;

    namespace local {
        Date date();
        Time time();
    }
    
    enum class WeekDay : uint8 {Monday, Tuesday, Wednesday, Thursday, Friday, Saturday, Sunday};

    class Date {
       public:
        Date();
        Date(int day);
        Date(int day, int month);
        Date(int day, int month, int year);

        int getDay();
        int getMonth();
        int getYear();
        WeekDay getWeekDay();

       private:
        int day_;
        int month_;
        int year_;
    };
};

#endif