cmake_minimum_required(VERSION 4.0)

project(ttt LANGUAGES C)

find_package(Curses REQUIRED)

include_directories(../include)

add_executable(ttt main.c)

target_link_libraries(ttt ${CURSES_LIBRARIES})

target_link_options(ttt PRIVATE -fsanitize=address)