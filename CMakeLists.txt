cmake_minimum_required(VERSION 3.16)

project(SystemMonitor VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
add_executable(SystemMonitor
    src/main.cpp
    src/MainWindow.cpp
    src/MainWindow.h
    src/CPUmonitor.cpp
    src/MemoryMonitor.cpp
) 
target_link_libraries(SystemMonitor PRIVATE Qt6::Widgets)
