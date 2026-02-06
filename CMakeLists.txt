cmake_minimum_required(VERSION 3.16)
project(MiniFM LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(minifm
    src/main.cpp
    src/CommandParser.cpp
    src/CommandDispatcher.cpp
    src/FileSystemService.cpp
    src/Utils.cpp

    src/commands/HelpCommand.cpp
    src/commands/ExitCommand.cpp
    src/commands/PwdCommand.cpp
    src/commands/LsCommand.cpp
    src/commands/CdCommand.cpp
    src/commands/InfoCommand.cpp
    src/commands/MkdirCommand.cpp
    src/commands/TouchCommand.cpp
    src/commands/RmCommand.cpp
    src/commands/RmdirCommand.cpp
    src/commands/RenameCommand.cpp
    src/commands/CpCommand.cpp
    src/commands/MvCommand.cpp
)

target_include_directories(minifm PRIVATE src src/commands)