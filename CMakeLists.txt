cmake_minimum_required(VERSION 3.16)
project(monitui CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ftxui REQUIRED)

add_executable(sys_monitor main.cpp)

target_link_libraries(sys_monitor PRIVATE 
    ftxui::screen
    ftxui::dom
    ftxui::component
)