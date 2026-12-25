/**
 * @file ActionLogger.hpp
 * @brief Объявление класса ActionLogger и перечисления LogLevel для логирования действий пользователя.
 */

#ifndef CALENDAR_CORE_ACTIONLOGGER_HPP
#define CALENDAR_CORE_ACTIONLOGGER_HPP

#include <string>

/**
 * @brief Уровни важности сообщений журнала.
 */
enum class LogLevel {
    DEBUG = 0,   ///< Отладочная информация (выводится также в консоль).
    INFO = 1,    ///< Стандартные информационные сообщения о действиях.
    WARNING = 2, ///< Предупреждения о нештатных, но некритичных ситуациях.
    ERROR = 3    ///< Критические ошибки.
};

/**
 * @brief Класс для записи, просмотра и очистки истории действий пользователя.
 */
class ActionLogger {
private:
    std::string logFilePath_;              ///< Путь к файлу журнала событий.
    LogLevel minLevel_ = LogLevel::INFO;   ///< Минимальный уровень важности для записи логов.

    /**
     * @brief Преобразует значение LogLevel в строковое представление.
     * @param level Уровень логирования.
     * @return Строка ("DEBUG", "INFO", "WARNING" или "ERROR").
     */
    static std::string levelToString(LogLevel level);

public:
    /**
     * @brief Конструктор логгера.
     * @param path Путь к файлу журнала (по умолчанию "data/history.log").
     */
    explicit ActionLogger(const std::string& path = "data/history.log");

    /**
     * @brief Устанавливает минимальный порог важности записываемых событий.
     * @param level Новый минимальный уровень логирования.
     */
    void setLogLevel(LogLevel level);

    /**
     * @brief Записывает событие в журнал с текущей датой и временем.
     * @param action Описание выполненного действия.
     * @param level Уровень важности сообщения (по умолчанию LogLevel::INFO).
     */
    void log(const std::string& action, LogLevel level = LogLevel::INFO);

    /**
     * @brief Выводит содержимое файла истории действий в стандартный поток вывода.
     */
    void showHistory() const;

    /**
     * @brief Полностью очищает файл журнала событий.
     */
    void clearHistory();
};

#endif // CALENDAR_CORE_ACTIONLOGGER_HPP
