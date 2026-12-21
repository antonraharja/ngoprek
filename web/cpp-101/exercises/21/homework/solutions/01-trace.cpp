// Homework 21, problem 1 -- solution: Trace it.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o trace exercises/21/homework/solutions/01-trace.cpp
// Run:     ./trace

#include <iostream>

int main() {
    int a = 1;
    int b = 2;
    int* p = &a;
    int* q = &b;

    *p = *q + 10;  // a = 12
    q = p;         // q now points at a as well
    *q = *q + 1;   // a = 13
    b = 5;         // nobody points at b any more

    std::cout << a << " " << b << " " << *p << " " << *q << "\n";
    return 0;
}
