// Homework 12, problem 2 -- solution.
//
// The sum of three ints is an int, and int / int drops the decimals.
// Casting the sum to double makes the division a decimal division.

#include <stdio.h>

int main(void) {
    int first = 7;
    int second = 8;
    int third = 8;

    printf("Scores: %d %d %d\n", first, second, third);

    int sum = first + second + third;
    double average = (double)sum / 3;
    printf("Average: %.2f\n", average);
    return 0;
}
