/**
 * @file MainMenuMode.hpp
 * @brief Объявление класса MainMenuMode (главное меню приложения).
 */

#ifndef CALENDAR_MODES_MAINMENUMODE_HPP
#define CALENDAR_MODES_MAINMENUMODE_HPP

#include "modes/Mode.hpp"

/**
 * @brief Режим главного меню: проверка уведомлений, вывод срочных задач и навигация.
 */
class MainMenuMode : public Mode {
private:
    /**
     * @brief Проверяет и отображает уведомления, сработавшие с последнего визита в главное меню.
     * @param showEmptyMessage Выводить ли заголовок, если новых уведомлений нет.
     */
    void checkAndShowNotifications(bool showEmptyMessage);

public:
    /**
     * @brief Конструктор главного меню.
     * @param ctx Ссылка на контекст приложения.
     */
    explicit MainMenuMode(AppContext& ctx);

    /** @brief Запускает главный цикл меню приложения. */
    void run() override;
};

#endif // CALENDAR_MODES_MAINMENUMODE_HPP
