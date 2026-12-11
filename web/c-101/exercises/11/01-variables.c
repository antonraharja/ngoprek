// Chapter 11 example: declare two variables, print them, change one.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o variables exercises/11/01-variables.c
// Run:     .\variables.exe

#include <stdio.h>

int main(void) {
    int level = 7;
    int hit_points = 95;

    printf("Level: %d\n", level);
    printf("HP: %d\n", hit_points);

    hit_points = 60;    // assignment: replace the old value
    printf("HP after the hit: %d\n", hit_points);
    return 0;
}
