// Homework 13, problem 2 -- solution.
//
// The digit characters '0' to '9' have the codes 48 to 57, in order,
// so digit - '0' is the value of the digit.

#include <stdio.h>

int main(void) {
    char digit = '7';
    int value = digit - '0';

    printf("'%c' has code %d and value %d\n", digit, digit, value);
    printf("%d x 3 = %d\n", value, value * 3);
    return 0;
}
