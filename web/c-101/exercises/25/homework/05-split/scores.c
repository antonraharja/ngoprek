// Homework 25, challenge: Split a program.
//
// This program works, but everything is in one file. Split it into
// three files in this folder:
//   stats.h  the prototypes of the public functions, with an include guard,
//   stats.c  the definitions,
//   main.c   main only.
// Decide which functions belong in the header. A helper that only
// stats.c uses stays out of the header and becomes static.
// scores.c can stay as it is: the new compile command does not list it.
// Compile the new files with:
//   gcc -std=c17 -Wall -Wextra -pedantic -o scores exercises/25/homework/05-split/main.c exercises/25/homework/05-split/stats.c
// The output must stay the same:
//   Scores: 72 95 64 88 81
//   Lowest 64, highest 95
//   Average 80.0
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o scores exercises/25/homework/05-split/scores.c
// Run:     ./scores

#include <stdio.h>

int sum(const int values[], size_t count);
int lowest(const int values[], size_t count);
int highest(const int values[], size_t count);
double average(const int values[], size_t count);
void print_values(const char label[], const int values[], size_t count);

int main(void) {
    const int SCORES[] = {72, 95, 64, 88, 81};
    size_t count = sizeof(SCORES) / sizeof(SCORES[0]);

    print_values("Scores", SCORES, count);
    printf("Lowest %d, highest %d\n", lowest(SCORES, count), highest(SCORES, count));
    printf("Average %.1f\n", average(SCORES, count));
    return 0;
}

int sum(const int values[], size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

int lowest(const int values[], size_t count) {
    int result = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] < result) {
            result = values[i];
        }
    }
    return result;
}

int highest(const int values[], size_t count) {
    int result = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] > result) {
            result = values[i];
        }
    }
    return result;
}

double average(const int values[], size_t count) {
    return (double) sum(values, count) / count;
}

void print_values(const char label[], const int values[], size_t count) {
    printf("%s:", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %d", values[i]);
    }
    printf("\n");
}
