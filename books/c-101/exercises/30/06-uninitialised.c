// Chapter 30 example: this program has a bug on purpose. total is never
// set to 0, so the sum starts from whatever was in that memory.
// AddressSanitizer does not report it; -O2 makes GCC warn about it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o uninitialised exercises/30/06-uninitialised.c
// Run:     ./uninitialised

#include <stdio.h>

int sum(const int *values, size_t count) {
    int total;                          // BUG: should be int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

int main(void) {
    int scores[4] = {70, 85, 90, 95};
    printf("Total: %d\n", sum(scores, 4));
    return 0;
}
