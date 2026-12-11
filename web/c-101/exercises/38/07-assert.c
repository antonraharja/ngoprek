// Chapter 38 example: assert for mistakes in the program itself. Calling
// average with no values is a bug in the calling code, not bad input, so
// average checks it with assert. The second call in main is that bug.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o assert exercises/38/07-assert.c
// Run:     ./assert

#include <assert.h>
#include <stddef.h>
#include <stdio.h>

// Returns the average of the count values. count must not be 0.
double average(const int *values, size_t count) {
    assert(values != NULL);
    assert(count > 0);

    int sum = 0;
    for (size_t i = 0; i < count; i++) {
        sum += values[i];
    }
    return (double) sum / count;
}

int main(void) {
    const int scores[4] = {70, 85, 90, 64};
    printf("Average of 4: %.2f\n", average(scores, 4));
    printf("Average of 0: %.2f\n", average(scores, 0));     // the bug
    return 0;
}
