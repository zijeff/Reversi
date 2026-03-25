cmake_minimum_required(VERSION 3.20)
project(ReversiConsole LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(ReversiConsole
    src/main.cpp
    src/Board.cpp
    src/HumanPlayer.cpp
    src/EasyAIPlayer.cpp
    src/MediumAIPlayer.cpp
    src/HardAIPlayer.cpp
    src/Game.cpp
)

target_include_directories(ReversiConsole PRIVATE src)

if (MSVC)
    target_compile_options(ReversiConsole PRIVATE /utf-8)
endif()
