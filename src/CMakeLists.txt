cmake_minimum_required(VERSION 3.15...3.31)

project(Chipoctle VERSION 0.1
                  DESCRIPTION "CHIP-8 emulator"
                  LANGUAGES C)

set(CMAKE_C_STANDARD_REQUIRED TRUE)
set(CMAKE_C_STANDARD 99)

find_package(SDL2 REQUIRED)

add_library(libchipoctle STATIC emulator.h emulator.c)

add_executable(chipoctle main.c)
target_include_directories(chipoctle PRIVATE ${SDL2_INCLUDE_DIRS})
target_link_libraries(chipoctle PRIVATE libchipoctle
                                PRIVATE ${SDL2_LIBRARIES})
