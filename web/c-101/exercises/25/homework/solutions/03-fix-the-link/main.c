// Homework 25, problem 3 -- solution: main.c calls greeting_count()
// instead of reading the counter.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o greet exercises/25/homework/solutions/03-fix-the-link/main.c exercises/25/homework/solutions/03-fix-the-link/greet.c
// Run:     ./greet

#include <stdio.h>

#include "greet.h"

int main(void) {
    greet("Keiko");
    greet("Budi");
    printf("Greetings so far: %d\n", greeting_count());
    return 0;
}
