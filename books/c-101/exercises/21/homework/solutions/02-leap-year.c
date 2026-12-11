// Homework 21, problem 2 -- solution.
//
// The rule as early returns, from the most specific case to the most
// general one: divisible by 400 is a leap year, by 100 is not, by 4
// is. Anything else is not.

#include <stdbool.h>
#include <stdio.h>

bool is_leap_year(int year) {
    if (year % 400 == 0) {
        return true;
    }
    if (year % 100 == 0) {
        return false;
    }
    return year % 4 == 0;
}

int main(void) {
    printf("1900: %d\n", is_leap_year(1900));
    printf("2000: %d\n", is_leap_year(2000));
    printf("2024: %d\n", is_leap_year(2024));
    printf("2026: %d\n", is_leap_year(2026));
    return 0;
}
