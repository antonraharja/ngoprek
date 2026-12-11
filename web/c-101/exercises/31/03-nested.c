// Chapter 31 example: a struct that holds an array and another struct.
// Member access chains from left to right: s.born.year, s.scores[1].
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o nested exercises/31/03-nested.c
// Run:     ./nested

#include <stdio.h>

struct date {
    int year;
    int month;
    int day;
};

struct student {
    char name[20];
    struct date born;
    int scores[3];
};

int main(void) {
    struct student ana = {
        .name = "Ana",
        .born = {.year = 2011, .month = 4, .day = 9},
        .scores = {78, 85, 91},
    };

    ana.scores[0] = 80;
    ana.born.day++;

    printf("%s, born %d-%02d-%02d\n", ana.name, ana.born.year, ana.born.month, ana.born.day);
    int total = 0;
    for (size_t i = 0; i < 3; i++) {
        printf("Test %zu: %d\n", i + 1, ana.scores[i]);
        total += ana.scores[i];
    }
    printf("Total: %d\n", total);
    return 0;
}
