// Chapter 09 example: combining conditions with &&, || and !.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o logic exercises/09/02-logic.cpp
// Run:     ./logic

#include <iostream>

int main() {
    int age = 15;
    bool with_parent = true;
    bool banned = false;

    bool old_enough = age >= 18 || (age >= 13 && with_parent);

    if (old_enough && !banned) {
        std::cout << "Welcome in.\n";
    } else {
        std::cout << "Sorry, not today.\n";
    }
    return 0;
}
