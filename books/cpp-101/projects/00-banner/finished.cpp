// Part 1 mini-project: Banner (finished version).
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o banner projects/00-banner/finished.cpp
// Run:     ./banner

// Banner for Keiko's game club.
#include <iostream>

int main() {
    std::cout << "+------------------------------+\n";
    std::cout << "|                              |\n";
    std::cout << "|       K E I K O ' S          |\n";
    std::cout << "|       \\\\ GAME CLUB //        |\n";
    std::cout << "|                              |\n";
    std::cout << "|  Members: " << 4 + 3 << "                  |\n";
    std::cout << "|  Next meeting: \"Friday\"      |\n";
    std::cout << "|                              |\n";
    std::cout << "+------------------------------+\n";
    return 0;
}
