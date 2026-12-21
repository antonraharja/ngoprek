cmake_minimum_required(VERSION 3.22)
project(tested LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -pedantic)

add_library(text text.cpp)

enable_testing()
add_executable(text_test text_test.cpp)
target_link_libraries(text_test PRIVATE text)
add_test(NAME text COMMAND text_test)
