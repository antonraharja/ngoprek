// Chapter 12 example: updating a variable with compound assignment,
// ++ and --.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o updating exercises/12/03-updating.c
// Run:     .\updating.exe

#include <stdio.h>

int main(void) {
    int gold = 100;

    gold = gold + 50;           // the long way
    printf("gold = %d\n", gold);

    gold += 50;                 // the same, shorter
    printf("gold = %d\n", gold);

    gold -= 30;
    printf("gold = %d\n", gold);

    gold *= 2;
    printf("gold = %d\n", gold);

    gold /= 4;
    printf("gold = %d\n", gold);

    int lives = 3;
    lives++;                    // one more
    printf("lives = %d\n", lives);
    lives--;                    // one less
    lives--;
    printf("lives = %d\n", lives);
    return 0;
}
