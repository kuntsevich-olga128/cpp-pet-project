#ifndef CALENDAR_MODES_MAINMENUMODE_HPP
#define CALENDAR_MODES_MAINMENUMODE_HPP

#include "modes/Mode.hpp"

class MainMenuMode : public Mode {
private:
    void checkAndShowNotifications(bool showEmptyMessage);

public:
    explicit MainMenuMode(AppContext& ctx);
    void run() override;
};

#endif // CALENDAR_MODES_MAINMENUMODE_HPP
