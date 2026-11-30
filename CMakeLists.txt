cmake_minimum_required(VERSION 3.16)
project(TheLastCopy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(TheLastCopy sfml_main.cpp)
target_link_libraries(TheLastCopy PRIVATE sfml-graphics sfml-window sfml-system)
