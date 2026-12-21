// Chapter 21 example: a pointer to const and a const pointer. This
// file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o const-error exercises/21/07-const-error.cpp
// Run:     (does not compile)

int main() {
    int score = 50;
    int bonus = 5;

    const int* view = &score;  // may not change the value
    view = &bonus;             // fine: it may point elsewhere
    *view = 10;

    int* const fixed = &score; // may not point elsewhere
    *fixed = 10;               // fine: it may change the value
    fixed = &bonus;
    return 0;
}
