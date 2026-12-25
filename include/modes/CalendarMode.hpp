/**
 * @file CalendarMode.hpp
 * @brief Объявление класса CalendarMode для просмотра расписания по периодам.
 */

#ifndef CALENDAR_MODES_CALENDARMODE_HPP
#define CALENDAR_MODES_CALENDARMODE_HPP

#include "modes/Mode.hpp"
#include "core/DateTime.hpp"
#include <string>

/**
 * @brief Режим просмотра задач и заметок за выбранный день, неделю, месяц или год.
 */
class CalendarMode : public Mode {
private:
    size_t maxItemsLimit_ = 0; ///< Максимальное число выводимых элементов (0 — без ограничений).

    /**
     * @brief Фильтрует, сортирует по дате/времени и выводит элементы в заданном диапазоне.
     * @param start Начальная дата диапазона.
     * @param end Конечная дата диапазона.
     * @param periodTitle Заголовок периода для отображения в консоли.
     */
    void showItemsInRange(const chrono::Date& start, const chrono::Date& end, const std::string& periodTitle) const;

    /** @brief Обрабатывает команду просмотра за конкретный день. */
    void handleDay(const std::string& arg) const;

    /** @brief Обрабатывает команду просмотра за неделю (this, next, last, дата или номер недели). */
    void handleWeek(const std::string& arg) const;

    /** @brief Обрабатывает команду просмотра за месяц. */
    void handleMonth(const std::string& arg) const;

    /** @brief Обрабатывает команду просмотра за год. */
    void handleYear(const std::string& arg) const;

    /** @brief Запрашивает у пользователя и устанавливает лимит отображаемых элементов. */
    void handleSetLimit();

public:
    /**
     * @brief Конструктор режима календаря.
     * @param ctx Ссылка на контекст приложения.
     */
    explicit CalendarMode(AppContext& ctx);

    /** @brief Запускает интерактивный цикл режима календаря. */
    void run() override;
};

#endif // CALENDAR_MODES_CALENDARMODE_HPP
