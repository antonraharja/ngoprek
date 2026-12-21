// Chapter 13 example: a plain reference needs a variable. This file
// does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o no-variable exercises/13/06-no-variable.cpp
// Run:     (does not compile)

void heal(int& health) {
    health += 20;
}

int main() {
    heal(50);
    return 0;
}
