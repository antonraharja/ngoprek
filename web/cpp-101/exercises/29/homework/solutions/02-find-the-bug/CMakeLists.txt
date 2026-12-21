cmake_minimum_required(VERSION 3.22)
project(find_the_bug LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -pedantic)

add_library(median median.cpp)

enable_testing()
add_executable(median_test median_test.cpp)
target_link_libraries(median_test PRIVATE median)
add_test(NAME median COMMAND median_test)
