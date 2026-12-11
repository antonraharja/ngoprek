// Chapter 10 example: this file has three bugs. Fix them one at a
// time, compiling after each fix, until it compiles with no errors or
// warnings and prints exactly:
//   Checking...
//   All fixed!
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o bugs exercises/10/01-three-bugs.c
// Run:     .\bugs.exe

#include <stdio.h>

int main(void) {
    puts("Checking...")
    prinft("All fixed!\n");
    return 0;
