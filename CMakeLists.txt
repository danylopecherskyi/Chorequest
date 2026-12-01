cmake_minimum_required(VERSION 3.10)
project(chorequest LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(chorequest
    src/main.cpp
    src/Game.cpp
    src/Quest.cpp
    src/Player.cpp
    src/BonusSystem.cpp
    src/StreakTracker.cpp
    src/PhotoVerifier.cpp
    src/QuestManager.cpp
    src/SaveManager.cpp
)

target_include_directories(chorequest PRIVATE include)

if(MSVC)
    target_compile_options(chorequest PRIVATE /utf-8 /W4)
else()
    target_compile_options(chorequest PRIVATE -Wall -Wextra)
endif()
