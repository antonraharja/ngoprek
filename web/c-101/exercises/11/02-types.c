// Chapter 11 example: one variable of each basic type.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o types exercises/11/02-types.c
// Run:     .\types.exe

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int level = 7;          // a whole number
    double speed = 1.5;     // a number with a decimal point
    char grade = 'A';       // one character, in single quotes
    bool alive = true;      // true or false

    printf("Level: %d\n", level);
    printf("Speed: %.2f\n", speed);
    printf("Grade: %c\n", grade);
    printf("Alive: %d\n", alive);   // a bool prints as 1 or 0
    return 0;
}
