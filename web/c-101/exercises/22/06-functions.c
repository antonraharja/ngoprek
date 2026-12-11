// Chapter 22 example: pass an array and its element count to functions.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o functions exercises/22/06-functions.c
// Run:     ./functions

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

int sum(const int values[], size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

int main(void) {
    int week[7] = {3, 5, 2, 8, 6, 4, 7};
    int weekend[2] = {9, 1};
    size_t week_count = sizeof(week) / sizeof(week[0]);
    size_t weekend_count = sizeof(weekend) / sizeof(weekend[0]);

    print_values(week, week_count);
    printf("Sum: %d\n", sum(week, week_count));

    print_values(weekend, weekend_count);
    printf("Sum: %d\n", sum(weekend, weekend_count));
    return 0;
}
