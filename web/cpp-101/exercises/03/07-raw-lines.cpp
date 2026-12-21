// Chapter 03 example: raw strings across several lines, and a raw
// string that contains )".
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o raw-lines exercises/03/07-raw-lines.cpp
// Run:     ./raw-lines

#include <iostream>

int main() {
    std::cout << R"(+------+
| menu |
+------+
)";
    std::cout << R"x(The pattern ")" ends a raw string.)x" << "\n";
    return 0;
}
