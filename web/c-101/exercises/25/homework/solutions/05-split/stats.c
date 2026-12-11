// Homework 25, challenge -- solution: the stats module.
//
// sum is a static helper. It comes first in the file, so average can
// call it without a prototype.

#include <stdio.h>

#include "stats.h"

static int sum(const int values[], size_t count) {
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
