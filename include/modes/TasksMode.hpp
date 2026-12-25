/**
 * @file TasksMode.hpp
 * @brief Объявление класса TasksMode для управления задачами.
 */

#ifndef CALENDAR_MODES_TASKSMODE_HPP
#define CALENDAR_MODES_TASKSMODE_HPP

#include "modes/Mode.hpp"
#include <string>
#include <vector>

/**
 * @brief Интерактивный режим создания, редактирования, тегирования, фильтрации задач и настройки их уведомлений.
 */
class TasksMode : public Mode {
private:
    /** @brief Запрашивает данные у пользователя и создает новую задачу. */
    void handleAddTask();

    /** @brief Открывает интерактивное меню редактирования или удаления существующей задачи. */
    void handleRedactTask();

    /**
     * @brief Открывает подменю добавления, удаления и просмотра тегов задачи.
     * @param task Ссылка на редактируемый объект Task.
     */
    void handleManageTags(Task& task);

    /**
     * @brief Выводит список задач с фильтрацией по статусу, тегам или дате.
     * @param args Строка с параметрами фильтрации.
     */
    void handleShowTasks(const std::string& args);

    /**
     * @brief Управляет списком запланированных уведомлений для выбранной задачи.
     * @param task Ссылка на редактируемый объект Task.
     */
    void handleRedactNotifications(Task& task);

    /**
     * @brief Ищет задачу по точному или частичному совпадению имени без учета регистра.
     * @param query Поисковый запрос.
     * @return Индекс задачи в векторе context_.tasks или -1, если ничего не найдено / действие отменено.
     */
    int findTaskIndexByName(const std::string& query) const;

public:
    /**
     * @brief Конструктор режима управления задачами.
     * @param ctx Ссылка на общий контекст приложения AppContext.
     */
    explicit TasksMode(AppContext& ctx);

    /** @brief Запускает основной цикл обработки команд режима задач. */
    void run() override;
};

#endif // CALENDAR_MODES_TASKSMODE_HPP
