// Homework 13, problem 4.
// This file compiles with two warnings. Fix the array sizes so that
// it compiles with no warnings and prints exactly:
//   Jakarta (JKT)
// Do not change the text in quotes.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o room exercises/13/homework/04-room-for-the-end.c
// Run:     .\room.exe

#include <stdio.h>

int main(void) {
    char city[4] = "Jakarta";
    char code[3] = "JKT";

    printf("%s (%s)\n", city, code);
    return 0;
}
