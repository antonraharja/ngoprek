// Chapter 07 example: insert, erase, a string of repeated characters,
// empty and clear.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o change-text exercises/07/08-change-text.cpp
// Run:     ./change-text

#include <iostream>
#include <string>

int main() {
    std::string text = "Hello world";

    text.insert(5, ",");
    std::cout << text << "\n";

    text.erase(0, 7);
    std::cout << text << "\n";

    std::string line(10, '-');
    std::cout << line << "\n";

    std::cout << std::boolalpha << "empty: " << text.empty() << "\n";
    text.clear();
    std::cout << "empty: " << text.empty() << ", size " << text.size() << "\n";
    return 0;
}
