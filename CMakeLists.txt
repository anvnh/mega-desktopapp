cmake_minimum_required(VERSION 3.10)
project(mega-desktop-app CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(mega/sdk)

add_executable(mega-desktop-app main.cpp)

target_link_libraries(mega-desktop-app PRIVATE mega)
