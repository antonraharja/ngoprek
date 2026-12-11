// Homework 22, problem 3: Count above a limit.
//
// Write a function
//   size_t count_above(const int values[], size_t count, int limit)
// that returns how many elements are greater than limit. Call it for
// both arrays below with a limit of 50 and print:
//   Morning: 3 above 50
//   Evening: 1 above 50
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o count-above exercises/22/homework/03-count-above.c
// Run:     ./count-above

#include <stdio.h>

void print_values(const int values[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", values[i]);
    }
    printf("\n");
}

// TODO: write count_above here.

int main(void) {
    int morning[6] = {12, 55, 70, 41, 50, 63};
    int evening[3] = {80, 20, 35};

    print_values(morning, sizeof(morning) / sizeof(morning[0]));
    print_values(evening, sizeof(evening) / sizeof(evening[0]));

    // TODO: call count_above for both arrays and print the two lines,
    // in place of this placeholder line:
    puts("TODO: replace this line");
    return 0;
}
