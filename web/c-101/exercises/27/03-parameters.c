// Chapter 27 example: int values[] and int *values are the same
// parameter. The function receives a pointer to the first element.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o parameters exercises/27/03-parameters.c
// Run:     ./parameters

#include <stdio.h>

int sum_brackets(const int values[], size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

int sum_pointer(const int *values, size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

int main(void) {
    int week[7] = {3, 5, 2, 8, 6, 4, 7};
    size_t count = sizeof(week) / sizeof(week[0]);

    printf("sum_brackets: %d\n", sum_brackets(week, count));
    printf("sum_pointer:  %d\n", sum_pointer(week, count));

    // Only the last three days: start at element 4.
    printf("Last three:   %d\n", sum_pointer(week + 4, 3));
    printf("Last three:   %d\n", sum_brackets(&week[4], 3));
    return 0;
}
