cmake_minimum_required(VERSION 3.10)
project(version_help_widget_consumer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# CI uses this project to make sure the installed package can be consumed.
find_package(version_help_widget CONFIG REQUIRED)

add_executable(version_help_widget_consumer main.cpp)
target_link_libraries(version_help_widget_consumer PRIVATE version_help::widget)
