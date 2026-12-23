#ifndef CALENDAR_MODES_NOTESMODE_HPP
#define CALENDAR_MODES_NOTESMODE_HPP

#include "modes/Mode.hpp"
#include <string>

class NotesMode : public Mode {
private:
    void handleAddNote();
    void handleRedactNote();
    void handleRedactNotifications(Note& note);
    void handleShowNotes(const std::string& args);
    int findNoteIndexByName(const std::string& query) const;

public:
    explicit NotesMode(AppContext& ctx);
    void run() override;
};

#endif // CALENDAR_MODES_NOTESMODE_HPP
