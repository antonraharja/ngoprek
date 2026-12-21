// Chapter 17 example: the numbers behind an enum class.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o enum-values exercises/17/11-enum-values.cpp
// Run:     ./enum-values

#include <iostream>

enum class Level { easy = 1, normal = 2, hard = 5 };

int bonus(Level level) {
    using enum Level;
    switch (level) {
    case easy:
        return 0;
    case normal:
        return 10;
    case hard:
        return 50;
    }
    return 0;
}

int main() {
    Level level = Level::hard;
    std::cout << "hard is " << static_cast<int>(level) << "\n";
    std::cout << "bonus " << bonus(level) << "\n";

    Level from_number = static_cast<Level>(2);
    std::cout << std::boolalpha;
    std::cout << "2 is normal: " << (from_number == Level::normal) << "\n";
    std::cout << "easy < hard: " << (Level::easy < Level::hard) << "\n";
    return 0;
}
