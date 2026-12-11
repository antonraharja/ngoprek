// Homework 24, problem 2: Fix the scope errors.
//
// This file does not compile: every error is a variable used outside
// its scope. Fix them all, so that it compiles with no warnings and
// prints:
//   Checked 5 scores
//   Best score: 90
//   3 of 5 passed
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o fix-scope exercises/24/homework/02-fix-scope.c
// Run:     ./fix-scope

#include <stdio.h>

void print_report(int passed) {
    printf("%d of %zu passed\n", passed, count);
}

int main(void) {
    int scores[5] = {72, 45, 90, 58, 81};
    size_t count = sizeof(scores) / sizeof(scores[0]);
    int passed = 0;

    for (size_t i = 0; i < count; i++) {
        if (scores[i] >= 60) {
            passed++;
        }
        if (i == 0 || scores[i] > best) {
            int best = scores[i];
        }
    }

    printf("Checked %zu scores\n", i);
    printf("Best score: %d\n", best);
    print_report(passed);
    return 0;
}
