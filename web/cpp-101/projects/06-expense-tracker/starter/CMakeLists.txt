cmake_minimum_required(VERSION 3.22)
project(expenses LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(SANITIZE "Build with the sanitizers" ON)
add_compile_options(-Wall -Wextra -pedantic)
if(SANITIZE)
    add_compile_options(-g -fsanitize=address,undefined)
    add_link_options(-fsanitize=address,undefined)
endif()

add_library(ledger expense.cpp ledger.cpp)

add_executable(expenses main.cpp)
target_link_libraries(expenses PRIVATE ledger)

enable_testing()
add_executable(ledger_test ledger_test.cpp)
target_link_libraries(ledger_test PRIVATE ledger)
add_test(NAME ledger COMMAND ledger_test)
