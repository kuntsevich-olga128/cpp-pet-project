#ifndef CALENDAR_MODES_MODE_HPP
#define CALENDAR_MODES_MODE_HPP

#include <vector>
#include "models/Note.hpp"
#include "models/Task.hpp"
#include "core/ActionLogger.hpp"
#include "core/Storage.hpp"
#include "core/MyVector.hpp"

struct AppContext {
    MyVector<Note> notes;
    MyVector<Task> tasks;
    ActionLogger logger;
    Storage storage;
};

class Mode {
protected:
    AppContext& context_;
public:
    explicit Mode(AppContext& ctx);
    virtual ~Mode() = default;
    virtual void run() = 0;
};

#endif // CALENDAR_MODES_MODE_HPP
