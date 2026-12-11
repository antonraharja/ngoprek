// Chapter 09 example: one printf call per placeholder type.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o placeholders exercises/09/01-placeholders.c
// Run:     .\placeholders.exe

#include <stdio.h>

int main(void) {
    printf("Name: %s\n", "Keiko");      // %s: a string
    printf("Level: %d\n", 7);           // %d: a whole number
    printf("Speed: %f\n", 1.5);         // %f: a decimal, 6 digits
    printf("Price: %.2f\n", 1.5);       // %.2f: a decimal, 2 digits
    printf("Grade: %c\n", 'A');         // %c: one character
    printf("Progress: %d%%\n", 75);     // %%: a percent sign
    return 0;
}
