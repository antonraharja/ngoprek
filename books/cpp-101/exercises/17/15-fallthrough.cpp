// Chapter 17 example: a case without break. This file compiles with a
// warning, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o fallthrough exercises/17/15-fallthrough.cpp
// Run:     ./fallthrough

#include <iostream>
#include <string>

std::string rank_name(int rank) {
    std::string name;
    switch (rank) {
    case 1:
        name = "ace";
    case 11:
        name = "jack";
        break;
    default:
        name = std::to_string(rank);
        break;
    }
    return name;
}

int main() {
    std::cout << rank_name(1) << " " << rank_name(11) << " " << rank_name(7) << "\n";
    return 0;
}
