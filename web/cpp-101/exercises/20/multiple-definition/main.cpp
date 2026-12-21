// Chapter 20 example: one function, defined in two object files. This
// folder does not link, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o multiple main.cpp report.cpp
// Run:     (does not link)

#include "helpers.h"
#include "report.h"

int main() {
    report(twice(5));
    return 0;
}
