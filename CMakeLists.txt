cmake_minimum_required(VERSION 4.2)
project(airportProject)

set(CMAKE_CXX_STANDARD 20)

add_executable(airportProject
        src/main.cpp
        src/menu.cpp
        src/utils.cpp
        src/fileManager.cpp
        src/planes.cpp
        src/flights.cpp
        src/passengers.cpp
        src/calculations.cpp
)

target_include_directories(airportProject PRIVATE include)
