/**
 * @file DateTime.hpp
 * @brief Классы Date, Time и вспомогательные функции для работы с датой и временем.
 */

#ifndef CALENDAR_CORE_DATETIME_HPP
#define CALENDAR_CORE_DATETIME_HPP

#include <compare>
#include <cstdint>
#include <ctime>
#include <sstream>
#include <vector>

/**
 * @brief Пространство имен для работы с календарными датами, временем и диапазонами.
 */
namespace chrono {
    class Date;
    class Time;

    /**
     * @brief Функции для получения текущего локального времени системы.
     */
    namespace local {
        /**
         * @brief Возвращает текущую локальную дату.
         * @return Объект Date с сегодняшней датой.
         */
        [[nodiscard]] Date date();

        /**
         * @brief Возвращает текущее локальное время (часы и минуты).
         * @return Объект Time с текущим временем.
         */
        [[nodiscard]] Time time();
    }
    
    /**
     * @brief Дни недели.
     */
    enum class WeekDay : std::uint8_t {
        Monday, Tuesday, Wednesday, Thursday, Friday, Saturday, Sunday
    };

    /**
     * @brief Класс, представляющий календарную дату (день, месяц, год).
     */
    class Date {
       public:
        /** @brief Создает объект с текущей локальной датой. */
        Date();

        /**
         * @brief Создает дату с указанным днем и текущими месяцем и годом.
         * @param day День месяца.
         */
        Date(int day);

        /**
         * @brief Создает дату с указанными днем, месяцем и текущим годом.
         * @param day День месяца.
         * @param month Номер месяца (1–12).
         */
        Date(int day, int month);

        /**
         * @brief Создает дату с валидацией переданных значений.
         * @param day День месяца (1–31 в зависимости от месяца и года).
         * @param month Номер месяца (1–12).
         * @param year Год.
         * @throws std::out_of_range Если месяц или день выходят за допустимые пределы.
         */
        Date(int day, int month, int year);

        /** @brief Возвращает день месяца. */
        [[nodiscard]] int getDay() const;

        /** @brief Возвращает номер месяца (1–12). */
        [[nodiscard]] int getMonth() const;

        /** @brief Возвращает год. */
        [[nodiscard]] int getYear() const;

        /**
         * @brief Форматирует дату в строку вида "ДД.ММ.ГГГГ".
         * @return Строковое представление даты.
         */
        [[nodiscard]] std::string toString() const;

        /**
         * @brief Вычисляет день недели для данной даты.
         * @return Значение перечисления WeekDay.
         */
        WeekDay getWeekDay() const;

        friend int dateDifference(const Date& a, const Date& b);
        friend std::strong_ordering operator <=>(const Date& a, const Date& b);
        friend bool operator==(const Date& a, const Date& b);

       private:
        int day_;   ///< День месяца.
        int month_; ///< Номер месяца.
        int year_;  ///< Год.
        bool checkInvariant(int day, int month, int year);
    };

    /**
     * @brief Парсит дату из строки формата "ДД", "ДД.ММ" или "ДД.ММ.ГГ[ГГ]".
     * @param str Строка с датой.
     * @return Объект Date.
     * @throws std::invalid_argument Если формат строки некорректен.
     */
    Date parseDate(const std::string& str);

    /**
     * @brief Вычисляет разницу в днях между двумя датами (b - a).
     * @param a Начальная дата.
     * @param b Конечная дата.
     * @return Количество дней между датами.
     */
    int dateDifference(const Date& a, const Date& b);

    /**
     * @brief Класс, представляющий время суток (часы и минуты).
     */
    class Time {
       public:
        /** @brief Создает объект с текущим локальным временем. */
        Time();

        /**
         * @brief Создает время с указанным часом и 00 минутами.
         * @param hour Час (0–23).
         */
        Time(int hour);

        /**
         * @brief Создает время с проверкой корректности значений.
         * @param hour Час (0–23).
         * @param minute Минута (0–59).
         * @throws std::out_of_range Если часы или минуты вне допустимого диапазона.
         */
        Time(int hour, int minute);

        /** @brief Возвращает часы (0–23). */
        int getHour() const;

        /** @brief Возвращает минуты (0–59). */
        int getMinute() const;

        /**
         * @brief Форматирует время в строку вида "ЧЧ:ММ".
         * @return Строковое представление времени.
         */
        [[nodiscard]] std::string toString() const;

        friend std::strong_ordering operator<=>(const Time& a, const Time& b);
        friend bool operator==(const Time& a, const Time& b);

       private:
        int hour_;   ///< Часы.
        int minute_; ///< Минуты.
    };

    /**
     * @brief Проверяет, является ли год високосным.
     * @param year Год.
     * @return true, если год високосный, иначе false.
     */
    bool isLeapYear(int year);

    /**
     * @brief Возвращает количество дней в заданном месяце и году.
     * @param month Номер месяца (1–12).
     * @param year Год.
     * @return Количество дней в месяце.
     * @throws std::invalid_argument Если номер месяца вне диапазона 1–12.
     */
    int daysInMonth(int month, int year);

    /**
     * @brief Сдвигает дату на заданное количество дней.
     * @param date Исходная дата.
     * @param days Число дней (положительное или отрицательное).
     * @return Новая дата.
     */
    Date addDays(const Date& date, int days);

    /**
     * @brief Преобразует двузначный год (00–26, 70–99) в четырехзначный.
     * @param y Год в сокращенном или полном формате.
     * @return Четырехзначный год.
     * @throws std::invalid_argument Если год не поддерживается.
     */
    int expandShortYear(int y);

    /**
     * @brief Возвращает даты понедельника и воскресенья для недели, содержащей указанную дату.
     * @param date Опорная дата.
     * @return Пара дат {понедельник, воскресенье}.
     */
    std::pair<Date, Date> getWeekRangeByDate(const Date& date);

    /**
     * @brief Возвращает границы недели по её порядковому номеру в году.
     * @param weekNum Номер недели (1–53).
     * @param year Год.
     * @return Пара дат {понедельник, воскресенье}.
     * @throws std::invalid_argument Если номер недели вне диапазона 1–53.
     */
    std::pair<Date, Date> getWeekRangeByNumber(int weekNum, int year);

    /**
     * @brief Возвращает первый и последний день месяца по строке "ММ" или "ММ.ГГ[ГГ]".
     * @param str Строка с месяцем.
     * @return Пара дат {первый_день, последний_день}.
     */
    std::pair<Date, Date> getMonthRange(const std::string& str);

    /**
     * @brief Возвращает границы года (01.01 и 31.12) по строке "ГГ" или "ГГГГ".
     * @param str Строка с годом.
     * @return Пара дат {1 января, 31 декабря}.
     */
    std::pair<Date, Date> getYearRange(const std::string& str);

    /**
     * @brief Парсит время из строки формата "ЧЧ:ММ".
     * @param str Строка со временем.
     * @return Объект Time.
     * @throws std::invalid_argument Если формат некорректен.
     */
    Time parseTime(const std::string& str);

    /**
     * @brief Парсит дату и время из строки ("ДД.ММ.ГГГГ ЧЧ:ММ", только дата или только время).
     * @param str Входная строка.
     * @return Пара {Date, Time} (по умолчанию время 09:00, если не указано).
     * @throws std::invalid_argument Если строка пуста или некорректна.
     */
    std::pair<Date, Time> parseDateAndTime(const std::string& str);

    /** @brief Проверяет, что момент (d1, t1) позже или равен моменту (d2, t2). */
    bool isAfterOrEqual(const Date& d1, const Time& t1, const Date& d2, const Time& t2);

    /** @brief Проверяет, что момент (d1, t1) строго позже момента (d2, t2). */
    bool isStrictlyAfter(const Date& d1, const Time& t1, const Date& d2, const Time& t2);
};

#endif
