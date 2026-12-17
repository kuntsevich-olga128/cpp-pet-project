#include <iostream>
#include <string>
#include "modes/Mode.hpp"
#include "modes/MainMenuMode.hpp"
#include "modes/TasksMode.hpp"
//#include "modes/NotesMode.hpp"
//#include "modes/CalendarMode.hpp"
#include "core/DateTime.hpp"

int main(int argc, char* argv[]) {
    AppContext context;
    context.tasks = context.storage.loadTasks();
    context.notes = context.storage.loadNotes();

   /* Task demoTask("Finish C++ Planner Main Menu", chrono::local::date(), chrono::local::time(), "Test urgent task");
    demoTask.addTag("urgent");
    context.tasks.push_back(demoTask); */

    std::string startMode = "menu";
    if (argc > 1) {
        startMode = argv[1];
    }

    if (startMode == "--tasks" || startMode == "tasks") {
        TasksMode(context).run();
    } else if (startMode == "--notes" || startMode == "notes") {
  //      NotesMode(context).run();
    } else if (startMode == "--calendar" || startMode == "calendar") {
    //    CalendarMode(context).run();
    } else {
        MainMenuMode(context).run();
    }

    return 0;
}
