// Chapter 16 example: an if without braces guards only one line.
// This file compiles with a warning on purpose. Read the warning,
// run the program, then add the braces.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o braces exercises/16/04-missing-braces.c
// Run:     ./braces

#include <stdio.h>

int main(void) {
    int gold = 5;

    if (gold >= 10)
        puts("You buy a sword.");
        puts("Your gold goes down by 10.");

    printf("Gold: %d\n", gold);
    return 0;
}
