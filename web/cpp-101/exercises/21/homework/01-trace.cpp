// Homework 21, problem 1: Trace it. Predict the output before you run
// it.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o trace exercises/21/homework/01-trace.cpp
// Run:     ./trace

#include <iostream>

int main() {
    int a = 1;
    int b = 2;
    int* p = &a;
    int* q = &b;

    *p = *q + 10;
    q = p;
    *q = *q + 1;
    b = 5;

    std::cout << a << " " << b << " " << *p << " " << *q << "\n";
    return 0;
}
