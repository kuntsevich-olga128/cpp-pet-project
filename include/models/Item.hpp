/**
 * @file Item.hpp
 * @brief Базовый абстрактный класс Item для элементов календаря (задач и заметок).
 */

#ifndef CALENDAR_MODELS_ITEM_HPP
#define CALENDAR_MODELS_ITEM_HPP

#include "core/DateTime.hpp"
#include "core/MyVector.hpp"
#include <string>
#include <utility>

/**
 * @brief Абстрактный базовый класс для сущностей, привязанных к дате и времени.
 */
class Item {
protected:
    std::string name_;                                               ///< Название элемента.
    chrono::Date date_;                                              ///< Целевая дата или дедлайн.
    chrono::Time time_;                                              ///< Целевое время или время дедлайна.
    std::string description_;                                        ///< Подробное описание.
    MyVector<std::pair<chrono::Date, chrono::Time>> notifications_;  ///< Список запланированных уведомлений.

public:
    /** @brief Конструктор по умолчанию. */
    Item() = default;

    /**
     * @brief Конструктор с параметрами.
     * @param name Название элемента.
     * @param date Дата элемента.
     * @param time Время элемента (по умолчанию 23:59).
     * @param desc Текстовое описание (по умолчанию пустое).
     */
    Item(const std::string& name, const chrono::Date& date, const chrono::Time& time = chrono::Time(23, 59), const std::string& desc = "");

    /** @brief Виртуальный деструктор. */
    virtual ~Item() = default;
    
    /** @brief Возвращает название элемента. */
    std::string getName() const;

    /** @brief Устанавливает новое название элемента. */
    void setName(const std::string& name);

    /** @brief Возвращает дату элемента. */
    chrono::Date getDate() const;

    /** @brief Устанавливает новую дату элемента. */
    void setDate(const chrono::Date& date);
    
    /** @brief Возвращает время элемента. */
    chrono::Time getTime() const;

    /** @brief Устанавливает новое время элемента. */
    void setTime(const chrono::Time& time);
    
    /** @brief Возвращает описание элемента. */
    std::string getDescription() const;

    /** @brief Устанавливает новое описание элемента. */
    void setDescription(const std::string& desc);
    
    /**
     * @brief Добавляет новое уведомление.
     * @param date Дата срабатывания уведомления.
     * @param time Время срабатывания уведомления.
     */
    void addNotification(const chrono::Date& date, const chrono::Time& time);

    /** @brief Удаляет все уведомления элемента. */
    void clearNotifications();

    /**
     * @brief Удаляет уведомление по индексу.
     * @param index Индекс уведомления в списке.
     */
    void removeNotification(size_t index);

    /** @brief Возвращает константную ссылку на список уведомлений. */
    const MyVector<std::pair<chrono::Date, chrono::Time>>& getNotifications() const;

    /** @brief Чисто виртуальный метод для вывода информации об элементе в консоль. */
    virtual void printInfo() const = 0;
};

#endif // CALENDAR_MODELS_ITEM_HPP
