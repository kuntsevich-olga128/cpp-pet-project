/**
 * @file Task.hpp
 * @brief Объявление класса Task (задача с дедлайном, статусами и тегами).
 */

#ifndef CALENDAR_MODELS_TASK_HPP
#define CALENDAR_MODELS_TASK_HPP

#include "models/Item.hpp"
#include <set>
#include <string>

/**
 * @brief Класс задачи с поддержкой срочности, статуса выполнения и пользовательских тегов.
 */
class Task : public Item {
private:
    bool isUrgent_ = false;             ///< Флаг срочности задачи.
    bool isCompleted_ = false;          ///< Флаг выполнения задачи.
    std::set<std::string> customTags_;  ///< Множество пользовательских тегов.

public:
    /** @brief Конструктор по умолчанию. */
    Task() = default;

    /**
     * @brief Создает задачу с указанным дедлайном.
     * @param name Название задачи.
     * @param deadlineDate Дата дедлайна.
     * @param deadlineTime Время дедлайна (по умолчанию 23:59).
     * @param desc Описание задачи (опционально).
     */
    Task(const std::string& name, const chrono::Date& deadlineDate, const chrono::Time& deadlineTime = chrono::Time(23, 59), const std::string& desc = "");

    /** @brief Устанавливает флаг срочности. */
    void setUrgent(bool urgent);

    /** @brief Проверяет, является ли задача срочной. */
    bool isUrgent() const;

    /** @brief Устанавливает статус выполнения задачи. */
    void setCompleted(bool completed);

    /** @brief Проверяет, выполнена ли задача. */
    bool isCompleted() const;

    /**
     * @brief Добавляет тег к задаче.
     * @details Системные теги ("urgent", "not_urgent", "complete", "incomplete") обновляют соответствующие флаги.
     * @param tag Имя тега.
     */
    void addTag(const std::string& tag);

    /**
     * @brief Удаляет пользовательский тег.
     * @param tag Имя удаляемого тега.
     */
    void removeTag(const std::string& tag);

    /**
     * @brief Проверяет наличие системного или пользовательского тега у задачи.
     * @param tag Имя проверяемого тега.
     * @return true, если тег присутствует.
     */
    bool hasTag(const std::string& tag) const;

    /** @brief Выводит список всех тегов задачи в консоль. */
    void printTags() const;

    /** @brief Возвращает множество пользовательских тегов. */
    const std::set<std::string>& getCustomTags() const;

    /** @brief Выводит подробную информацию о задаче в консоль. */
    void printInfo() const override;
};

#endif // CALENDAR_MODELS_TASK_HPP
