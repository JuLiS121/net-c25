cmake_minimum_required(VERSION 3.10)

project(GameText VERSION 1.0)

link_directories(${CMAKE_SOURCE_DIR})

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED True)

add_executable(game_text game_text.c)

target_link_libraries(game_text PRIVATE game)

