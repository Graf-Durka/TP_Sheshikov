cmake_minimum_required(VERSION 3.14 FATAL_ERROR) 
project(task1 VERSION 0.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenMP REQUIRED)
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")

add_executable(task1 task1.cpp)
add_executable(task2 task2.cpp)

target_link_libraries(task1 PRIVATE OpenMP::OpenMP_CXX)
target_compile_options(task1 PRIVATE ${OpenMP_CXX_FLAGS})

target_link_libraries(task2 PRIVATE OpenMP::OpenMP_CXX)
target_compile_options(task2 PRIVATE ${OpenMP_CXX_FLAGS})

