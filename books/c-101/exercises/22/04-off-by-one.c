// Chapter 22 example: this program has a bug on purpose.
// The loop runs while i <= count, so the last round reads scores[5],
// one element past the end of the array. Compile it, run it, then
// change <= to < and run it again.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o off-by-one exercises/22/04-off-by-one.c
// Run:     ./off-by-one

#include <stdio.h>

int main(void) {
    int scores[5] = {90, 85, 72, 64, 99};
    size_t count = sizeof(scores) / sizeof(scores[0]);
    int total = 0;

    for (size_t i = 0; i <= count; i++) {      // BUG: should be i < count
        total += scores[i];
    }

    printf("Total: %d\n", total);
    return 0;
}
