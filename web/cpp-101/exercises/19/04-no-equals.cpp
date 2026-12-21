// Chapter 19 example: comparing a struct without operator==. This
// file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o no-equals exercises/19/04-no-equals.cpp
// Run:     (does not compile)

struct Point {
    int x = 0;
    int y = 0;
};

int main() {
    Point a{1, 2};
    Point b{1, 2};
    return a == b;
}
