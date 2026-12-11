// Chapter 21 example: functions that return a value.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o return-values exercises/21/03-return-values.c
// Run:     ./return-values

#include <stdio.h>

int square(int n) {
    return n * n;
}

int larger(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

double to_fahrenheit(double celsius) {
    return celsius * 9.0 / 5.0 + 32.0;
}

int main(void) {
    int area = square(7);
    printf("A 7 by 7 square has area %d\n", area);

    printf("Larger of 12 and 30: %d\n", larger(12, 30));
    printf("Larger of -5 and -9: %d\n", larger(-5, -9));

    printf("25.0 C is %.1f F\n", to_fahrenheit(25.0));
    printf("Sum of two squares: %d\n", square(3) + square(4));
    return 0;
}
