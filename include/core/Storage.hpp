/**
 * @file Storage.hpp
 * @brief Объявление класса Storage для сериализации и загрузки данных приложения.
 */

#ifndef CALENDAR_CORE_STORAGE_HPP
#define CALENDAR_CORE_STORAGE_HPP

#include <string>
#include <vector>
#include <optional>
#include <utility>
#include "models/Task.hpp"
#include "models/Note.hpp"
#include "core/DateTime.hpp"

/**
 * @brief Класс для сохранения и загрузки задач, заметок и времени последнего визита из текстовых файлов.
 */
class Storage {
private:
    std::string tasksPath_;         ///< Путь к файлу хранения задач.
    std::string notesPath_;         ///< Путь к файлу хранения заметок.
    std::string lastMenuVisitPath_; ///< Путь к файлу времени последнего открытия главного меню.

public:
    /**
     * @brief Конструктор хранилища.
     * @param tasksPath Путь к файлу задач.
     * @param notesPath Путь к файлу заметок.
     * @param lastMenuVisitPath Путь к файлу с отметкой последнего визита.
     */
    explicit Storage(const std::string& tasksPath = "data/tasks.txt",
                     const std::string& notesPath = "data/notes.txt",
                     const std::string& lastMenuVisitPath = "data/last_menu_visit.txt");

    /**
     * @brief Сохраняет список задач в файл (с перезаписью).
     * @param tasks Вектор задач для сохранения.
     */
    void saveTasks(const MyVector<Task>& tasks) const;

    /**
     * @brief Загружает список задач из файла.
     * @return Вектор загруженных задач (поврежденные строки пропускаются).
     */
    MyVector<Task> loadTasks() const;

    /**
     * @brief Сохраняет список заметок в файл (с перезаписью).
     * @param notes Вектор заметок для сохранения.
     */
    void saveNotes(const MyVector<Note>& notes) const;

    /**
     * @brief Загружает список заметок из файла.
     * @return Вектор загруженных заметок (поврежденные строки пропускаются).
     */
    MyVector<Note> loadNotes() const;

    /**
     * @brief Сохраняет дату и время последнего посещения главного меню.
     * @param date Дата визита.
     * @param time Время визита.
     */
    void saveLastMenuVisit(const chrono::Date& date, const chrono::Time& time) const;

    /**
     * @brief Загружает дату и время последнего посещения главного меню.
     * @return std::optional с парой {Date, Time} или std::nullopt при отсутствии/ошибке чтения файла.
     */
    std::optional<std::pair<chrono::Date, chrono::Time>> loadLastMenuVisit() const;
};

#endif // CALENDAR_CORE_STORAGE_HPP
