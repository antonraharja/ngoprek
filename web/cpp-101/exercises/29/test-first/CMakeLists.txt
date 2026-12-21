cmake_minimum_required(VERSION 3.22)
project(test_first LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -pedantic)

add_library(score score.cpp)

enable_testing()
add_executable(score_test score_test.cpp)
target_link_libraries(score_test PRIVATE score)
add_test(NAME score COMMAND score_test)
