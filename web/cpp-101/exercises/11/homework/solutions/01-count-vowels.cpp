// Homework 11, problem 1 -- solution: Count vowels.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o count-vowels exercises/11/homework/solutions/01-count-vowels.cpp
// Run:     ./count-vowels

#include <iostream>
#include <string>

int main() {
    std::string text;
    std::cout << "Text: ";
    std::getline(std::cin, text);

    const std::string vowels = "aeiouAEIOU";
    int count = 0;
    for (char letter : text) {
        if (vowels.find(letter) != std::string::npos) {
            ++count;
        }
    }
    std::cout << count << " vowels\n";
    return 0;
}
