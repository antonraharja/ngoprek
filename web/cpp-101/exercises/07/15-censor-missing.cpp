// Chapter 07 example: replace with a position that find did not find.
// It stops with an error, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o censor-missing exercises/07/15-censor-missing.cpp
// Run:     ./censor-missing

#include <iostream>
#include <string>

int main() {
    std::string text = "The password is dragon7, do not tell.";
    std::string secret = "tiger";

    auto position = text.find(secret);
    text.replace(position, secret.size(), std::string(secret.size(), '*'));
    std::cout << text << "\n";
    return 0;
}
