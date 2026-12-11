// Homework 25, problem 3: Fix the link. See greet.h for the task.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o greet exercises/25/homework/03-fix-the-link/main.c exercises/25/homework/03-fix-the-link/greet.c
// Run:     ./greet

#include <stdio.h>

#include "greet.h"

int main(void) {
    greet("Keiko");
    greet("Budi");
    printf("Greetings so far: %d\n", greetings_made);
    return 0;
}
