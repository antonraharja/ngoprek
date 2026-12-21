// Chapter 23 example: std::move in a return statement. The compiler
// warns, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o return-move exercises/23/09-return-move.cpp
// Run:     ./return-move

#include <string>
#include <utility>
#include <vector>

std::vector<std::string> make_names() {
    std::vector<std::string> names = {"Keiko", "Arif"};
    return std::move(names);
}

int main() {
    return static_cast<int>(make_names().size());
}
