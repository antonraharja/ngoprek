// Homework 22, problem 3 -- solution.
//
// The function cannot find out how long the array is, so the caller
// passes the count. The same function then works for both arrays.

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

size_t count_above(const int values[], size_t count, int limit) {
    size_t above = 0;
    for (size_t i = 0; i < count; i++) {
        if (values[i] > limit) {
            above++;
        }
    }
    return above;
}

int main(void) {
    int morning[6] = {12, 55, 70, 41, 50, 63};
    int evening[3] = {80, 20, 35};
    size_t morning_count = sizeof(morning) / sizeof(morning[0]);
    size_t evening_count = sizeof(evening) / sizeof(evening[0]);

    print_values(morning, morning_count);
    print_values(evening, evening_count);

    printf("Morning: %zu above 50\n", count_above(morning, morning_count, 50));
    printf("Evening: %zu above 50\n", count_above(evening, evening_count, 50));
    return 0;
}
