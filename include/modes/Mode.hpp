/**
 * @file Mode.hpp
 * @brief Объявление структуры AppContext и базового класса Mode для режимов работы приложения.
 */

#ifndef CALENDAR_MODES_MODE_HPP
#define CALENDAR_MODES_MODE_HPP

#include <vector>
#include "models/Note.hpp"
#include "models/Task.hpp"
#include "core/ActionLogger.hpp"
#include "core/Storage.hpp"
#include "core/MyVector.hpp"

/**
 * @brief Общий контекст приложения, разделяемый между всеми режимами работы.
 */
struct AppContext {
    MyVector<Note> notes; ///< Коллекция всех заметок.
    MyVector<Task> tasks; ///< Коллекция всех задач.
    ActionLogger logger;  ///< Логгер действий пользователя.
    Storage storage;      ///< Менеджер сохранения и загрузки файлов.
};

/**
 * @brief Абстрактный базовый класс для интерактивных режимов меню.
 */
class Mode {
protected:
    AppContext& context_; ///< Ссылка на общий контекст приложения.

public:
    /**
     * @brief Конструктор режима.
     * @param ctx Ссылка на контекст приложения.
     */
    explicit Mode(AppContext& ctx);

    /** @brief Виртуальный деструктор. */
    virtual ~Mode() = default;

    /** @brief Запускает основной интерактивный цикл режима. */
    virtual void run() = 0;
};

#endif // CALENDAR_MODES_MODE_HPP
