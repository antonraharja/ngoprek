// Homework 14, problem 1.
// Build the full name "Keiko Tanaka" in the array full with one
// snprintf call, from first and last. Then print exactly:
//   Keiko Tanaka (12 characters)
// using strlen for the number.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o fullname exercises/14/homework/01-full-name.c
// Run:     .\fullname.exe

#include <stdio.h>
#include <string.h>

int main(void) {
    char first[] = "Keiko";
    char last[] = "Tanaka";
    char full[32] = "";

    // TODO: write the code here, in place of this placeholder line:
    printf("TODO: %s %s [%s]\n", first, last, full);
    return 0;
}
