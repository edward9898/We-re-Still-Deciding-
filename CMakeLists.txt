cmake_minimum_required(VERSION 3.16)
project(TheLastCopy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(TheLastCopy sfml_main.cpp)

find_package(SFML 2.5 COMPONENTS graphics window system QUIET)

if(SFML_FOUND)
    target_link_libraries(TheLastCopy PRIVATE sfml-graphics sfml-window sfml-system)
else()
    find_package(SFML 3 CONFIG QUIET)
    if(SFML_FOUND)
        target_compile_features(TheLastCopy PRIVATE cxx_std_17)
        target_link_libraries(TheLastCopy PRIVATE SFML::Graphics)
    else()
        message(FATAL_ERROR "SFML was not found. Install SFML 2.5+ or SFML 3 and configure CMake again.")
    endif()
endif()
