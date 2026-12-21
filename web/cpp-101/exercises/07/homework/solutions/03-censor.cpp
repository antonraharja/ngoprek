// Homework 07, problem 3 -- solution: Censor.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o censor exercises/07/homework/solutions/03-censor.cpp
// Run:     ./censor

#include <iostream>
#include <string>

int main() {
    std::string text = "The password is dragon7, do not tell.";
    std::string secret = "dragon7";

    auto position = text.find(secret);
    text.replace(position, secret.size(), std::string(secret.size(), '*'));
    std::cout << text << "\n";
    return 0;
}
