// Chapter 08 example: more of std::format: a string as the result,
// numbered braces, signs, bool and literal braces.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o format-more exercises/08/07-format-more.cpp
// Run:     ./format-more

#include <format>
#include <iostream>
#include <string>

int main() {
    std::string line = std::format("{} scored {}", "Arif", 42);
    std::cout << line << "\n";
    std::cout << "length: " << line.size() << "\n";

    std::cout << std::format("{0} and {1}, {1} and {0}\n", "tea", "coffee");
    std::cout << std::format("{:+} {:+}\n", 5, -5);
    std::cout << std::format("{} {}\n", true, 2.50);
    std::cout << std::format("{{}} shows a pair of braces\n");
    return 0;
}
