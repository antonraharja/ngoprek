// Chapter 13 example: a std::string_view of a string that is already
// gone. It compiles without a warning, and the output is undefined.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o dangling-view exercises/13/12-dangling-view.cpp
// Run:     ./dangling-view

#include <iostream>
#include <string>
#include <string_view>

std::string make_name() {
    return "Keiko Tanaka, class 10A";
}

int main() {
    std::string_view name = make_name();
    std::cout << "[" << name << "]\n";

    std::string kept = make_name();
    std::string_view safe = kept;
    std::cout << "[" << safe << "]\n";
    return 0;
}
