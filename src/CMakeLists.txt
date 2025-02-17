cmake_minimum_required(VERSION 3.15...3.31)

project(Chipoctle VERSION 0.1
                  DESCRIPTION "CHIP-8 emulator"
                  LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED TRUE)

add_executable(chipoctle main.c)
