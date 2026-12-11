// Homework 07, problem 3: Fix the error.
//
// This file does not compile. There is more than one mistake.
// Fix everything until the last line printed is exactly:
//
//   All good now.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o fix exercises/07/homework/03-fix-the-error.c
// Run:     .\fix.exe

#include <studio.h>

int main(void) {
    Printf("Halfway there\n")
    printf("All good now.\n);
    return 0;
}
