// Chapter 25 example: a header that defines things instead of declaring
// them. Both .c files include it, so both get a copy, and the program
// does not link. Fixing it is part of the chapter.

#ifndef SCORE_H
#define SCORE_H

#include <stdio.h>

int high_score = 0;

void add_score(int score);

void print_score(int score) {
    printf("Score: %d (high score %d)\n", score, high_score);
}

#endif
