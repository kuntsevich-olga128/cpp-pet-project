/**
 * @file Note.hpp
 * @brief Объявление класса Note (заметка).
 */

#ifndef CALENDAR_MODELS_NOTE_HPP
#define CALENDAR_MODELS_NOTE_HPP

#include "models/Item.hpp"

/**
 * @brief Класс заметки, привязанной к определенной дате.
 */
class Note : public Item {
public:
    /** @brief Конструктор по умолчанию. */
    Note() = default;

    /**
     * @brief Создает заметку (время по умолчанию устанавливается на 23:59).
     * @param name Заголовок заметки.
     * @param date Дата заметки.
     * @param desc Текст заметки (опционально).
     */
    Note(const std::string& name, const chrono::Date& date, const std::string& desc = "");

    /** @brief Выводит информацию о заметке в консоль. */
    void printInfo() const override;
};

#endif // CALENDAR_MODELS_NOTE_HPP
