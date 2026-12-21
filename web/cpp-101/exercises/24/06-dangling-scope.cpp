// Chapter 24 example: a pointer to a variable whose block has ended.
// The compiler warns, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o dangling-scope exercises/24/06-dangling-scope.cpp
// Run:     ./dangling-scope

#include <iostream>

int main() {
    int* pointer = nullptr;
    {
        int number = 5;
        pointer = &number;
    }
    std::cout << *pointer << "\n";  // number is gone
    return 0;
}
