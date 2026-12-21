// Chapter 21 example: the star belongs to one name only. This file
// does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o declare-error exercises/21/06-declare-error.cpp
// Run:     (does not compile)

int main() {
    int score = 50;
    int* first, second;
    first = &score;
    second = &score;
    return *first + second;
}
