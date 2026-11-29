cmake_minimum_required(VERSION 3.28)
project(PROJET_LO21 C)

set(CMAKE_C_STANDARD 99)

add_library(LO21_Library projet_lo21_library.h projet_lo21_library.c)
add_executable(PROJET_LO21 main.c)

target_link_libraries(LO21_Library m)
target_link_libraries(PROJET_LO21 LO21_Library)
