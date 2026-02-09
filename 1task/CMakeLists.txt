cmake_minimum_required(VERSION 3.14 FATAL_ERROR) 
project(sin VERSION 0.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(DATA_TYPE "Data" OFF)
if(DATA_TYPE)
    add_compile_definitions(DATA_TYPE=1)
endif()

add_executable(sin sin.cpp)
