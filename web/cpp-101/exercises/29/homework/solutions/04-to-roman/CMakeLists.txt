cmake_minimum_required(VERSION 3.22)
project(to_roman LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -pedantic)

add_library(roman roman.cpp)

enable_testing()
add_executable(roman_test roman_test.cpp)
target_link_libraries(roman_test PRIVATE roman)
add_test(NAME roman COMMAND roman_test)
