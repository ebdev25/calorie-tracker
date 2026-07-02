# root CMake

cmake_minimum_required(VERSION 3.16)
project(calorie_tracker LANGUAGES CXX) # lets Cmake know we're using C++, look for C++ compilers

set(CMAKE_POSITION_INDEPENDENT_CODE ON) # this means that the generated machine code can be loaded at any memory address

# subdirectories
add_subdirectory(core)
add_subdirectory(platform)
add_subdirectory(apps/cli)
add_subdirectory(tests)
add_subdirectory(tools)
