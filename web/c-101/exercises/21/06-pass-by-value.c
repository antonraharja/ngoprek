// Chapter 21 example: a function gets a copy of each argument.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o pass-by-value exercises/21/06-pass-by-value.c
// Run:     ./pass-by-value

#include <stdio.h>

void add_bonus(int score) {
    score += 10;
    printf("Inside add_bonus: %d\n", score);
}

int with_bonus(int score) {
    return score + 10;
}

int main(void) {
    int score = 70;

    add_bonus(score);
    printf("After add_bonus: %d\n", score);

    score = with_bonus(score);
    printf("After with_bonus: %d\n", score);
    return 0;
}
