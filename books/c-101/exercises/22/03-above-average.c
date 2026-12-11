// Chapter 22 example: keep every value in an array, so the program can
// look at them a second time.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o above-average exercises/22/03-above-average.c
// Run:     ./above-average

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int temps[5] = {0};
    size_t count = sizeof(temps) / sizeof(temps[0]);
    char line[50] = "";
    int total = 0;

    for (size_t i = 0; i < count; i++) {
        printf("Temperature on day %zu: ", i + 1);
        fgets(line, sizeof line, stdin);
        temps[i] = atoi(line);
        total += temps[i];
    }

    double average = (double) total / count;
    printf("Average: %.1f\n", average);

    for (size_t i = 0; i < count; i++) {
        if (temps[i] > average) {
            printf("Day %zu was above average: %d\n", i + 1, temps[i]);
        }
    }
    return 0;
}
