// Chapter 23 example: count, sum, average, lowest and highest of an array.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o statistics exercises/23/02-statistics.c
// Run:     ./statistics

#include <stdio.h>

size_t count_at_least(const int values[], size_t count, int limit) {
    size_t matches = 0;
    for (size_t i = 0; i < count; i++) {
        if (values[i] >= limit) {
            matches++;
        }
    }
    return matches;
}

int sum(const int values[], size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

// count must be at least 1.
int lowest(const int values[], size_t count) {
    int result = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] < result) {
            result = values[i];
        }
    }
    return result;
}

// count must be at least 1.
size_t index_of_highest(const int values[], size_t count) {
    size_t best = 0;
    for (size_t i = 1; i < count; i++) {
        if (values[i] > values[best]) {
            best = i;
        }
    }
    return best;
}

int main(void) {
    int scores[8] = {72, 95, 60, 88, 95, 41, 79, 83};
    size_t count = sizeof(scores) / sizeof(scores[0]);

    int total = sum(scores, count);
    size_t best = index_of_highest(scores, count);

    printf("Scores:      %zu\n", count);
    printf("80 or more:  %zu\n", count_at_least(scores, count, 80));
    printf("Total:       %d\n", total);
    printf("Average:     %.1f\n", (double) total / count);
    printf("Lowest:      %d\n", lowest(scores, count));
    printf("Highest:     %d (index %zu)\n", scores[best], best);
    return 0;
}
