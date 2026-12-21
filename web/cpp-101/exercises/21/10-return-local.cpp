// Chapter 21 example: returning the address of a local variable. The
// compiler warns, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o return-local exercises/21/10-return-local.cpp
// Run:     ./return-local

#include <iostream>

int* make_number() {
    int number = 5;
    return &number;
}

int main() {
    int* pointer = make_number();
    std::cout << (pointer == nullptr ? "null" : "not null") << "\n";
    return 0;
}
