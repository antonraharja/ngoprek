// Homework 17, problem 2 -- solution.
//
// "Divides by 4 but not by 100" is one group, joined with &&.
// "Divides by 400" is the other. Either is enough, so || joins
// them. The parentheses are not needed, because && goes first, but
// they show the two groups and keep GCC from warning.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Year: ");
    fgets(line, sizeof line, stdin);
    int year = atoi(line);

    bool is_leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;

    if (is_leap) {
        printf("%d is a leap year.\n", year);
    } else {
        printf("%d is not a leap year.\n", year);
    }
    return 0;
}
