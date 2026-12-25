/**
 * @file NotesMode.hpp
 * @brief Объявление класса NotesMode для управления заметками.
 */

#ifndef CALENDAR_MODES_NOTESMODE_HPP
#define CALENDAR_MODES_NOTESMODE_HPP

#include "modes/Mode.hpp"
#include <string>

/**
 * @brief Интерактивный режим создания, редактирования, фильтрации заметок и настройки их уведомлений.
 */
class NotesMode : public Mode {
private:
    /** @brief Запрашивает данные у пользователя и создает новую заметку. */
    void handleAddNote();

    /** @brief Открывает интерактивное меню редактирования или удаления существующей заметки. */
    void handleRedactNote();

    /**
     * @brief Управляет списком запланированных уведомлений для выбранной заметки.
     * @param note Ссылка на редактируемый объект Note.
     */
    void handleRedactNotifications(Note& note);

    /**
     * @brief Выводит список заметок с фильтрацией по дате или диапазону дат.
     * @param args Аргументы фильтрации (например, "today", "ДД.ММ.ГГГГ" или "ДД.ММ.ГГГГ ДД.ММ.ГГГГ").
     */
    void handleShowNotes(const std::string& args);

    /**
     * @brief Ищет заметку по точному или частичному совпадению имени без учета регистра.
     * @param query Поисковый запрос.
     * @return Индекс заметки в векторе context_.notes или -1, если ничего не найдено / действие отменено.
     */
    int findNoteIndexByName(const std::string& query) const;

public:
    /**
     * @brief Конструктор режима управления заметками.
     * @param ctx Ссылка на общий контекст приложения AppContext.
     */
    explicit NotesMode(AppContext& ctx);

    /** @brief Запускает основной цикл обработки команд режима заметок. */
    void run() override;
};

#endif // CALENDAR_MODES_NOTESMODE_HPP
