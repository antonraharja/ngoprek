cmake_minimum_required(VERSION 3.22)
project(temperature LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(temperature main.cpp temperature.cpp)
target_compile_options(temperature PRIVATE -Wall -Wextra -pedantic)
