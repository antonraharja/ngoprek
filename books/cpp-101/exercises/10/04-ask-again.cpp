// Chapter 10 example: asking until the input is valid.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o ask-again exercises/10/04-ask-again.cpp
// Run:     ./ask-again

#include <iostream>
#include <limits>

int main() {
    int level = 0;

    while (true) {
        std::cout << "Level (1-5): ";
        if (std::cin >> level && level >= 1 && level <= 5) {
            break;
        }
        if (std::cin.eof()) {
            std::cout << "\nNo more input.\n";
            return 1;
        }
        std::cout << "Please type a number from 1 to 5.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "Starting level " << level << "\n";
    return 0;
}
