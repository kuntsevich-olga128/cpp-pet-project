cmake_minimum_required(VERSION 3.15)
project(CalendarPlanner VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

set(SOURCES
    src/main.cpp
    src/core/DateTime.cpp
    src/core/ActionLogger.cpp
    src/core/Storage.cpp
    src/models/Item.cpp
    src/models/Note.cpp
    src/models/Task.cpp
    src/modes/MainMenuMode.cpp
    src/modes/Mode.cpp
    src/modes/NotesMode.cpp
    src/modes/TasksMode.cpp
    src/modes/CalendarMode.cpp
)

add_executable(calendar ${SOURCES})

file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/data)

