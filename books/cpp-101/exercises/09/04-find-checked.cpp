// Chapter 09 example: using the result of find only when something
// was found.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o find-checked exercises/09/04-find-checked.cpp
// Run:     ./find-checked

#include <iostream>
#include <string>

int main() {
    std::string email;
    std::cout << "Email: ";
    std::cin >> email;

    if (auto at_sign = email.find('@'); at_sign != std::string::npos) {
        std::cout << "user: " << email.substr(0, at_sign) << "\n";
    } else {
        std::cout << "there is no @ in it\n";
    }
    return 0;
}
