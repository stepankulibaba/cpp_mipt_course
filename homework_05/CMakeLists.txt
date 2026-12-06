cmake_minimum_required(VERSION 3.16)
project(homework_05 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

foreach(task IN ITEMS task_1 task_2 task_3 task_4 task_5)
    add_executable(${task} ${task}/main.cpp)
    target_include_directories(${task} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
endforeach()
