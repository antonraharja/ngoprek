// Chapter 12 example: recursion, with a trace of every call.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o factorial exercises/12/12-factorial.cpp
// Run:     ./factorial

#include <iostream>
#include <string>

int factorial(int n, int depth) {
    std::string indent(depth * 2, ' ');
    std::cout << indent << "factorial(" << n << ")\n";
    if (n <= 1) {
        std::cout << indent << "returns 1\n";
        return 1;
    }
    int result = n * factorial(n - 1, depth + 1);
    std::cout << indent << "returns " << result << "\n";
    return result;
}

int main() {
    int result = factorial(4, 0);
    std::cout << "4! = " << result << "\n";
    return 0;
}
