// Chapter 22 example: a function can change the elements of the
// caller's array, but not the caller's int variable.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o change-caller exercises/22/07-change-caller.c
// Run:     ./change-caller

#include <stdio.h>

void add_bonus_to_one(int score, int bonus) {
    score += bonus;
    printf("Inside add_bonus_to_one: %d\n", score);
}

void add_bonus(int values[], size_t count, int bonus) {
    for (size_t i = 0; i < count; i++) {
        values[i] += bonus;
    }
}

int main(void) {
    int single = 70;
    int scores[3] = {70, 82, 64};

    add_bonus_to_one(single, 5);
    printf("single after the call: %d\n", single);

    add_bonus(scores, 3, 5);
    printf("scores after the call: %d, %d, %d\n", scores[0], scores[1], scores[2]);
    return 0;
}
