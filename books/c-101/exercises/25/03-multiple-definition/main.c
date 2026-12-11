// Chapter 25 example: this program does not link, on purpose.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o score exercises/25/03-multiple-definition/main.c exercises/25/03-multiple-definition/score.c
// Run:     ./score

#include "score.h"

int main(void) {
    add_score(40);
    add_score(75);
    add_score(60);
    return 0;
}
