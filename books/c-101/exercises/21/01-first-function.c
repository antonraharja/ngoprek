// Chapter 21 example: define a function and call it three times.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o first-function exercises/21/01-first-function.c
// Run:     ./first-function

#include <stdio.h>

void print_rule(void) {
    puts("--------------------");
}

int main(void) {
    print_rule();
    puts("Keiko Tanaka");
    puts("Level 12 ranger");
    print_rule();
    puts("Gold: 40");
    print_rule();
    return 0;
}
