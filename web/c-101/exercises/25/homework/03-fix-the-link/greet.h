// Homework 25, problem 3: Fix the link.
//
// Each file compiles, but the program does not link: the linker reports
// "multiple definition" twice. Fix it so that it compiles and links
// without errors or warnings, and prints:
//   Hello, Keiko!
//   Hello, Budi!
//   Greetings so far: 2
//
// Rules:
//   - The header keeps only what other files need to know.
//   - main.c may not use the counter variable directly. Make the counter
//     private to greet.c, and add a function greeting_count() that
//     returns it. Change main.c to call that function.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o greet exercises/25/homework/03-fix-the-link/main.c exercises/25/homework/03-fix-the-link/greet.c
// Run:     ./greet

#ifndef GREET_H
#define GREET_H

#include <stdio.h>

int greetings_made = 0;

void print_greeting(const char name[]) {
    printf("Hello, %s!\n", name);
}

void greet(const char name[]);

#endif
