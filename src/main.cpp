#include <iostream>
#include <string>
#include "modes/Mode.hpp"
#include "modes/MainMenuMode.hpp"
#include "modes/TasksMode.hpp"
#include "modes/NotesMode.hpp"
#include "modes/CalendarMode.hpp"
#include "core/DateTime.hpp"

int main(int argc, char* argv[]) {
    AppContext context;
    context.tasks = context.storage.loadTasks();
    context.notes = context.storage.loadNotes();

   /* Task demoTask("Finish C++ Planner Main Menu", chrono::local::date(), chrono::local::time(), "Test urgent task");
    demoTask.addTag("urgent");
    context.tasks.push_back(demoTask); */
    
    std::string startMode = "menu";
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--tasks" || arg == "tasks" || arg == "--mode=tasks") {
            startMode = "tasks";
        } else if (arg == "--notes" || arg == "notes" || arg == "--mode=notes") {
            startMode = "notes";
        } else if (arg == "--calendar" || arg == "calendar" || arg == "--mode=calendar") {
            startMode = "calendar";
        } else if (arg == "--log-level=DEBUG") {
            context.logger.setLogLevel(LogLevel::DEBUG);
        } else if (arg == "--log-level=WARNING") {
            context.logger.setLogLevel(LogLevel::WARNING);
        } else if (arg == "--log-level=ERROR") {
            context.logger.setLogLevel(LogLevel::ERROR);
        }
    }

    if (startMode == "--tasks" || startMode == "tasks") {
        TasksMode(context).run();
    } else if (startMode == "--notes" || startMode == "notes") {
        NotesMode(context).run();
    } else if (startMode == "--calendar" || startMode == "calendar") {
        CalendarMode(context).run();
    } else {
        MainMenuMode(context).run();
    }


    return 0;
}
