// Chapter 13 example: returning a reference to a local variable. It
// compiles with a warning, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o dangling exercises/13/09-dangling.cpp
// Run:     ./dangling

#include <iostream>
#include <string>

const std::string& broken() {
    std::string text = "hello";
    return text;
}

int main() {
    std::cout << broken().size() << "\n";
    return 0;
}
