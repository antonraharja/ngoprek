// Chapter 06 example: ++ before and after the variable.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o increment exercises/06/08-increment.cpp
// Run:     ./increment

#include <iostream>

int main() {
    int a = 5;
    int b = a++;
    std::cout << "a " << a << ", b " << b << "\n";

    int c = 5;
    int d = ++c;
    std::cout << "c " << c << ", d " << d << "\n";

    int score = 10;
    score += 5;
    score *= 2;
    score -= 1;
    score /= 2;
    std::cout << "score " << score << "\n";
    return 0;
}
