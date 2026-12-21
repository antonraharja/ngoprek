// Homework 07, problem 3: Censor. Replace one word in a sentence.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o censor exercises/07/homework/03-censor.cpp
// Run:     ./censor

#include <iostream>
#include <string>

int main() {
    std::string text = "The password is dragon7, do not tell.";
    std::string secret = "dragon7";

    // TODO: replace secret inside text with *******, one star for each
    // character. It must still work when secret has another length.
    std::cout << text << "\n";
    return 0;
}
