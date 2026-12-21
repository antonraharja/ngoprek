// Chapter 12 example: the order in which a program with functions
// runs.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o call-order exercises/12/04-call-order.cpp
// Run:     ./call-order

#include <iostream>

int doubled(int number) {
    std::cout << "  doubled starts with " << number << "\n";
    int result = number * 2;
    std::cout << "  doubled returns " << result << "\n";
    return result;
}

int main() {
    std::cout << "main starts\n";
    int a = doubled(5);
    std::cout << "main got " << a << "\n";
    int b = doubled(a) + 1;
    std::cout << "main got " << b << "\n";
    std::cout << "main ends\n";
    return 0;
}
