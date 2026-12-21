// Chapter 09 example: choosing between fixed values with switch.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o switch exercises/09/03-switch.cpp
// Run:     ./switch

#include <iostream>

int main() {
    char key = ' ';
    std::cout << "Move (w/a/s/d): ";
    std::cin >> key;

    switch (key) {
    case 'w':
        std::cout << "up\n";
        break;
    case 's':
        std::cout << "down\n";
        break;
    case 'a':
    case 'd':
        std::cout << "sideways\n";
        break;
    default:
        std::cout << "unknown key\n";
        break;
    }
    return 0;
}
